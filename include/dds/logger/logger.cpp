// #include "include/dds/logger/logger.h"
#include "logger.h"

LiDAR_logger::LiDAR_logger() : writer_(nullptr), error_(""){
  int argc = 1;
  char arg0[] = "lidar_logger";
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

  Logger::MessageTypeSupport_var ts = new Logger::MessageTypeSupportImpl;

  if(ts->register_type(par_, "") != DDS::RETCODE_OK) {
    error_ = std::string{"failed to create particiant \n"};
    return;
  }

  DDS::Topic_var top = par_->create_topic(
    "logger",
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

  Logger::MessageDataWriter_var message_writer =
    Logger::MessageDataWriter::_narrow(wri);

  if(CORBA::is_nil(message_writer.in())) {
    error_ = std::string{"failed to either create or narrow writer\n"};
    return;
  }

  writer_ = message_writer;

  std::string msg = "Initailzied LiDAR logger writer";
  std::string log_level = "INFO";
  send_log(std::move(msg), std::move(log_level));
}

LiDAR_logger::~LiDAR_logger() {
  par_->delete_contained_entities();
  dpf_->delete_participant(par_);
  TheServiceParticipant->shutdown();
}

int LiDAR_logger::send_log(std::string msg, std::string log_level) {
  
  if(CORBA::is_nil(writer_.in())) return -1;

  Logger::Message pub;
  pub.msg = msg.c_str();
  pub.log_level = log_level.c_str();

  DDS::ReturnCode_t ret = writer_->write(pub, DDS::HANDLE_NIL);

  if(ret != DDS::RETCODE_OK) return -1;
  std::cout << "Published: " << msg << " : " << log_level << std::endl;
  return 0;
}


