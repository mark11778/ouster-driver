#include "parse-packet.h"
#include "parse/lidar-config.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iterator>
#include <utility>
#include <type_traits>

lidar_packet::DataBlock* IMU_parse::parse(std::string_view raw) {
  if (raw.size() != sizeof(lidar_packet::DataBlock)) return nullptr;
  std::cout << " in imu parse\n";
  struct lidar_packet::DataBlock * out = new lidar_packet::DataBlock{};
  std::memset(out, 0, sizeof(*(out)));
  std::memcpy(out, raw.data(), sizeof(*(out)));
  printpkt(out);
  return out;
}

void IMU_parse::printpkt(const lidar_packet::DataBlock* val) const {
  std::cout << 
    "X acceleration : " << std::to_string(val->x_accel) << "\n" <<
    "Y acceleration : " << std::to_string(val->y_accel) << "\n" <<
    "Z acceleration : " << std::to_string(val->z_accel) << "\n" <<
    "X Angular Velocity: " << std::to_string(val->x_angVel) << "\n" <<
    "Y Angular Velocity: " << std::to_string(val->y_angVel) << "\n" <<
    "Z Angular Velocity: " << std::to_string(val->z_angVel) << "\n";
}

namespace {
constexpr double PI = 3.14159265358979323846;
constexpr double DEG_TO_RAD = PI / 180.0;
constexpr double MM_TO_M = 0.001;
}

LiDAR_parse::LiDAR_parse(PC_par& pc_topic) : pc_topic_(pc_topic) {
    worker_ = std::jthread([this](std::stop_token st) { worker_func_(st); });
    for (auto& worker : parse_worker_) {
        worker = std::jthread([this](std::stop_token st) { parse_worker_func_(st); });
    }
}

LiDAR_parse::~LiDAR_parse() {
    // Receiver must already be stopped. Flush its final (possibly partial) frame.
    seal_frame();
    // Drain accepted work before stopping the publisher.
    for (auto& worker : parse_worker_) worker.request_stop();
    pq_cv_.notify_all();
    for (auto& worker : parse_worker_) {
        if (worker.joinable()) worker.join();
    }
    worker_.request_stop();
    pub_cv_.notify_all();
    if (worker_.joinable()) worker_.join();
}

std::shared_ptr<LiDAR_parse::pc_msg>
LiDAR_parse::create_frame(std::uint16_t id) {
    for (auto& slot : frame_slots_) {
        if (!slot.expired()) continue;
        auto frame = std::make_shared<pc_msg>();
        frame->sequence = sequence_;
        frame->msg_.frame_id = id;
        // Host reception time, not the sensor's acquisition timestamp.
        frame->msg_.time = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        // Explicitly initialize all points, including missing columns, for
        // compatibility with generated DDS types that have custom constructors.
        for (auto& p : frame->msg_.cloud) {
            p.x = p.y = p.z = 0.0f;
            p.ref = 0;
        }
        slot = frame;
        return frame;
    }
    std::cerr << "Frame " << id << " dropped: live frame limit\n";
    return {};
}

void LiDAR_parse::parse(std::string_view raw) {
    static_assert(sizeof(lidar_packet::LiDAR_pkt) == 24832);
    static_assert(std::is_trivially_copyable_v<lidar_packet::LiDAR_pkt>);
    if (raw.size() != sizeof(lidar_packet::LiDAR_pkt)) return;

    WorkItem work;
    std::memcpy(&work.packet, raw.data(), sizeof(work.packet));
    const auto id = work.packet.hdr.frameID;

    if (!frame_initialized_ || id != cur_frame_) {
        if (frame_initialized_) {
            // Reject late packets, including across the 16-bit rollover.
            const auto delta = static_cast<std::uint16_t>(id - cur_frame_);
            if (delta >= 32768) return;
            seal_frame();
        }
        frame_initialized_ = true;
        cur_frame_ = id;
        ++sequence_;
        current_ = create_frame(id);
    }
    if (!current_) return; // Frame was dropped due to backpressure.

    ++current_->pkts_seen;
    work.frame = current_;
    std::bitset<WIDTH> newly_assigned;
    static_assert(sizeof(work.packet.cols) / sizeof(work.packet.cols[0]) == COLS_PER_PACKET);
    for (std::size_t j = 0; j < COLS_PER_PACKET; ++j) {
        const auto& col = work.packet.cols[j];
        const auto mid = col.hdr.MeasurementID;
        if (mid >= WIDTH || !(col.hdr.STA & 1u)) continue;
        if (current_->assigned_columns.test(mid) || newly_assigned.test(mid)) continue;
        newly_assigned.set(mid);
        work.columns.set(j);
    }
    if (work.columns.none()) return;

    {
        std::lock_guard queue_lock(pq_mtx_);
        if (work_q_.size() >= MAX_WORK) {
            ++current_->queue_drops;
            return; // Never wait for queue space.
        }
        work_q_.push_back(std::move(work));
        // Workers cannot pop this item until queue_lock is released.
        std::lock_guard frame_lock(current_->msg_mtx_);
        ++current_->pkts_rcv;
        ++current_->pending;
        current_->assigned_columns |= newly_assigned;
    }
    pq_cv_.notify_one();
}

std::size_t LiDAR_parse::calc_point(const lidar_packet::LiDAR_col& col, pc_msg& frame) {
    static_assert(sizeof(col.blk) / sizeof(col.blk[0]) == HEIGHT);
    const auto mid = col.hdr.MeasurementID;
    const double tx = LIDAR_TRANSFORM[0][3];
    const double tz = LIDAR_TRANSFORM[2][3];
    const double n = std::hypot(tx, tz);
    const double encoder = 2.0 * PI * (1.0 - static_cast<double>(mid) / WIDTH);
    const double cos_encoder = std::cos(encoder);
    const double sin_encoder = std::sin(encoder);
    std::size_t points = 0;
    for (std::size_t i = 0; i < HEIGHT; ++i) {
        const auto& block = col.blk[i];
        const std::uint32_t r = block.word1 & 0x7FFFFu;
        if (r == 0) continue; // No return; leave zero-initialized point.
        const double altitude = ALT_ANGLES.at(i) * DEG_TO_RAD;
        const double azimuth = -AZI_ANGLES.at(i) * DEG_TO_RAD;
        const double theta = encoder + azimuth;
        const double range = static_cast<double>(r) - n;
        const double cos_altitude = std::cos(altitude);
        auto& p = frame.msg_.cloud[mid * HEIGHT + i];
        p.x = static_cast<float>((range * std::cos(theta) * cos_altitude + tx * cos_encoder) * MM_TO_M);
        p.y = static_cast<float>((range * std::sin(theta) * cos_altitude + tx * sin_encoder) * MM_TO_M);
        p.z = static_cast<float>((range * std::sin(altitude) + tz) * MM_TO_M);
        // Preserve the existing signed int8 IDL's underlying reflectivity byte.
        p.ref = static_cast<decltype(p.ref)>(block.word2 & 0xFFu);
        ++points;
    }
    return points;
}

void LiDAR_parse::parse_worker_func_(std::stop_token st) {
    for (;;) {
        WorkItem work;
        {
            std::unique_lock lock(pq_mtx_);
            if (!pq_cv_.wait(lock, st, [this] { return !work_q_.empty(); })) return;
            work = std::move(work_q_.front());
            work_q_.pop_front();
        }
        std::size_t points = 0;
        for (std::size_t j = 0; j < COLS_PER_PACKET; ++j) {
            if (work.columns.test(j)) points += calc_point(work.packet.cols[j], *work.frame);
        }
        complete_work(work.frame, points);
    }
}

void LiDAR_parse::seal_frame() {
    auto frame = std::move(current_);
    if (!frame) return;
    bool ready = false;
    {
        std::lock_guard lock(frame->msg_mtx_);
        frame->sealed = true;
        if (frame->pending == 0 && !frame->queued_for_publish) {
            frame->queued_for_publish = true;
            ready = frame->pkts_rcv != 0;
        }
    }
    if (ready) enqueue_publish(frame);
}

void LiDAR_parse::complete_work(const std::shared_ptr<pc_msg>& frame, std::size_t points) {
    bool ready = false;
    {
        std::lock_guard lock(frame->msg_mtx_);
        ++frame->pkts_processed;
        frame->valid_points += points;
        --frame->pending;
        if (frame->sealed && frame->pending == 0 && !frame->queued_for_publish) {
            frame->queued_for_publish = true;
            ready = true;
        }
    }
    if (ready) enqueue_publish(frame);
}

void LiDAR_parse::enqueue_publish(const std::shared_ptr<pc_msg>& frame) {
    {
        std::lock_guard lock(pub_mtx_);
        if (frame->sequence <= last_started_) {
            ++dropped_ready_frames_;
            return;
        }
        // Keep ready frames ordered by acquisition, not worker completion.
        auto pos = std::lower_bound(publish_q_.begin(), publish_q_.end(), frame->sequence,
            [](const auto& f, std::uint64_t seq) { return f->sequence < seq; });
        publish_q_.insert(pos, frame);
        if (publish_q_.size() > MAX_PUBLISH) {
            publish_q_.pop_front();
            ++dropped_ready_frames_;
        }
    }
    pub_cv_.notify_one();
}

void LiDAR_parse::worker_func_(std::stop_token st) {
    for (;;) {
        std::shared_ptr<pc_msg> frame;
        std::size_t dropped_ready{};
        {
            std::unique_lock lock(pub_mtx_);
            if (!pub_cv_.wait(lock, st, [this] { return !publish_q_.empty(); })) return;
            frame = std::move(publish_q_.front());
            publish_q_.pop_front();
            // Reject any late completion older than this in-flight publication.
            last_started_ = frame->sequence;
            dropped_ready = dropped_ready_frames_;
        }
        // No parser or queue mutex is held during DDS serialization/write.
        const int ret = pc_topic_.publish_msg(frame->msg_);
        std::cout << "Frame: " << frame->msg_.frame_id
                  << " | RX packets: " << frame->pkts_seen
                  << " | Processed: " << frame->pkts_processed
                  << " | Queue drops: " << frame->queue_drops
                  << " | Columns: " << frame->assigned_columns.count()
                  << " | Valid points: " << frame->valid_points
                  << " | Dropped ready frames: " << dropped_ready
                  << " | DDS: " << ret << '\n';
    }
}
