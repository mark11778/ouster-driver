#include "dds/lidar/pc_par.h"

PC_par::PC_par(DDS::DomainParticipantFactory_var dpf) 
  : DDS_par(dpf) {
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

int PC_par::publish_msg(Lidar::PointCloud& pub) {
  if(CORBA::is_nil(writer_.in())) return -1;
  pub.time_sent = std::chrono::duration_cast<std::chrono::nanoseconds>(
    std::chrono::system_clock::now().time_since_epoch()).count();


  DDS::ReturnCode_t ret = writer_->write(pub, DDS::HANDLE_NIL);

  if(ret != DDS::RETCODE_OK) return -1;
  return 0;
}



