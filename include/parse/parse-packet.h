#pragma once

#include <array>
#include <bitset>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <stop_token>
#include <string_view>
#include <thread>

#include "parse/packet/packet_components.h"
#include "dds/lidar/pc_par.h"

class IMU_parse {
public:
    IMU_parse() = default;
    lidar_packet::DataBlock* parse(std::string_view raw);
private:
    void publish_data(lidar_packet::DataBlock*);
    void printpkt(const lidar_packet::DataBlock*) const;
};

class LiDAR_parse {
public:
    explicit LiDAR_parse(PC_par& pc_topic);
    ~LiDAR_parse();
    LiDAR_parse(const LiDAR_parse&) = delete;
    LiDAR_parse& operator=(const LiDAR_parse&) = delete;

    void parse(std::string_view raw);

private:
    static constexpr std::size_t WIDTH = 1024;
    static constexpr std::size_t HEIGHT = 128;
    static constexpr std::size_t COLS_PER_PACKET = 16;
    static constexpr std::size_t WORKERS = 5;
    static constexpr std::size_t MAX_WORK = 256;
    static constexpr std::size_t MAX_FRAMES = 8;
    static constexpr std::size_t MAX_PUBLISH = 2;

    struct pc_msg {
        std::mutex msg_mtx_;
        std::size_t pkts_seen{};
        std::size_t queue_drops{};
        std::size_t pkts_rcv{};
        std::size_t pkts_processed{};
        std::size_t pending{};
        std::size_t valid_points{};
        bool sealed{};
        bool queued_for_publish{};
        std::uint64_t sequence{};
        // Receiver alone accesses this bitset until the frame is sealed.
        std::bitset<WIDTH> assigned_columns;
        Lidar::PointCloud msg_{};
    };

    struct WorkItem {
        lidar_packet::LiDAR_pkt packet{};
        std::shared_ptr<pc_msg> frame;
        std::bitset<COLS_PER_PACKET> columns;
    };

    PC_par& pc_topic_;
    std::array<std::weak_ptr<pc_msg>, MAX_FRAMES> frame_slots_{};
    std::shared_ptr<pc_msg> current_;
    std::uint16_t cur_frame_{};
    std::uint64_t sequence_{};
    bool frame_initialized_{};

    std::mutex pq_mtx_;
    std::condition_variable_any pq_cv_;
    std::deque<WorkItem> work_q_;

    std::mutex pub_mtx_;
    std::condition_variable_any pub_cv_;
    std::deque<std::shared_ptr<pc_msg>> publish_q_;
    std::uint64_t last_started_{}; // pub_mtx_
    std::size_t dropped_ready_frames_{}; // pub_mtx_

    std::shared_ptr<pc_msg> create_frame(std::uint16_t id);
    void seal_frame();
    void complete_work(const std::shared_ptr<pc_msg>& frame, std::size_t points);
    void enqueue_publish(const std::shared_ptr<pc_msg>& frame);
    void parse_worker_func_(std::stop_token st);
    void worker_func_(std::stop_token st);
    std::size_t calc_point(const lidar_packet::LiDAR_col& col, pc_msg& frame);

    // threads last
    std::jthread worker_;
    std::array<std::jthread, WORKERS> parse_worker_;
};
