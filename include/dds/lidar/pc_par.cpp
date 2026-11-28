#include "dds/lidar/imu_par.h"

PC_par::PC_par() {

  dpf_ = TheParticipantFactory;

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

  Lidar::PointCloudTypeSupport_var ts = new Lidar::PointCloudTypeSupportImpl;

  if(ts->register_type(par_, "") != DDS::RETCODE_OK) {
    error_ = std::string{"failed to create particiant \n"};
    return;
  }

  DDS::Topic_var top = par_->create_topic(
    "point_cloud",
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

  Lidar::PointCloudDataWriter_var message_writer =
    Lidar::PointCloudDataWriter::_narrow(wri);

  if(CORBA::is_nil(message_writer.in())) {
    error_ = std::string{"failed to either create or narrow writer\n"};
    return;
  }

  writer_ = message_writer;
}

int PC_par::publish_msg(
    const uint16_t frameID, 
    const std::vector<point>* const cloud
) {
  if(CORBA::is_nil(writer_.in()) || !cloud) return -1;

  Lidar::PointCloud pub;
  pub.frame_id = frameID;

  for (int i = 0; i < (*cloud).size(); i++) {
    const point& p = (*cloud)[i];

    pub.cloud[i].x = p.x;
    pub.cloud[i].y = p.y;
    pub.cloud[i].z = p.z;
    pub.cloud[i].ref = p.reflectivity;
  }

  DDS::ReturnCode_t ret = writer_->write(pub, DDS::HANDLE_NIL);

  if(ret != DDS::RETCODE_OK) return -1;
  return 0;
}



