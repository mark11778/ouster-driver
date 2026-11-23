#include "dds/lidar/imu_par.h"

IMU_par::IMU_par(IMU_parse p_imu) 
  : parser_(p_imu) {
  int argc = 1;
  char arg0[] = "imu_data";
  char* argv[] = {arg0, nullptr};

  dpf_ = TheParticipantFactoryWithArgs(argc, argv);

  OpenDDS::DCPS::RcHandle<OpenDDS::RTPS::RtpsDiscovery> dis =
    OpenDDS::DCPS::make_rch<OpenDDS::RTPS::RtpsDiscovery> (
      "DEFAULT_RTPS"
    );
  TheServiceParticipant->add_discovery(dis);
  TheServiceParticipant->set_repo_domain(17, dis->key());

  par_ = dpf_->create_participant(
      17,
      PARTICIPANT_QOS_DEFAULT,
      0,
      OpenDDS::DCPS::DEFAULT_STATUS_MASK
      );

  if(!par_) {
    error_ = std::string{"creation of participant failed \n"};
    return;
  }

  Lidar::IMUTypeSupport_var ts = new Lidar::IMUTypeSupportImpl;

  if(ts->register_type(par_, "") != DDS::RETCODE_OK) {
    error_ = std::string{"failed to create particiant \n"};
    return;
  }

  DDS::Topic_var top = par_->create_topic(
    "imu_data",
    ts->get_type_name(),
    TOPIC_QOS_DEFAULT,
    nullptr,
    OpenDDS::DCPS::DEFAULT_STATUS_MASK
    );

  DDS::Publisher_var publisher = 
      par_->create_publisher(
          PUBLISHER_QOS_DEFAULT,
          nullptr,
          OpenDDS::DCPS::DEFAULT_STATUS_MASK
      );

  DDS::DataWriter_var wri =
    publisher->create_datawriter(
        top,
        DATAWRITER_QOS_DEFAULT,
        nullptr,
        OpenDDS::DCPS::DEFAULT_STATUS_MASK
      );

  Lidar::IMUDataWriter_var message_writer =
    Lidar::IMUDataWriter::_narrow(wri);

  if(CORBA::is_nil(message_writer.in())) {
    error_ = std::string{"failed to either create or narrow writer\n"};
    return;
  }

  writer_ = message_writer;
}

int IMU_par::publish_msg(std::string_view raw) {
  if(CORBA::is_nil(writer_.in())) return -1;

  lidar_packet::DataBlock* dat = parser_.parse(raw);

  Lidar::IMU pub;
  pub.timeIMU = dat->timeIMU;
  pub.timeACCEL = dat->timeAccel;
  pub.timeGYRO = dat->timeGyro;

  pub.x_accel = dat->x_accel;
  pub.y_accel = dat->y_accel;
  pub.z_accel = dat->z_accel;

  pub.x_angvel = dat->x_angVel;
  pub.y_angvel = dat->y_angVel;
  pub.z_angvel = dat->z_angVel;

  DDS::ReturnCode_t ret = writer_->write(pub, DDS::HANDLE_NIL);

  if(ret != DDS::RETCODE_OK) return -1;
  return 0;
}



