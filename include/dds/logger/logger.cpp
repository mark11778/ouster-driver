#include "include/dds/logger/logger.h"

LiDAR_logger::LiDAR_logger() : writer(nullptr), error(""){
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

  if(ts->regiester_type(par_, "") != DDS::RETCODE_OK) {
    error_ = std::string{"failed to create particiant \n"};
    return;
  }

  DDS::Topic_var top = par->create_topic()
    "logger",
    ts->get_type_name(),
    TOPIC_QOS_DEFAULT,
    nullptr,
    OpenDDS::DCPS::DEFAULT_STATUS_MASK
    );

  DDS::DataWriter_var wri =
    publisher->create_datawriter(
        top,
        DATAWEITER_QOS_DEFAULT,
        nullptr,
        OpenDDS::DCPS::DEFAULT_STATUS_MASK
      );

  Logger::MessageDataWriter_var message_writer =
    Logger::MessageDatawriter::_narrow(wri);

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

int LiDAR_logger::send_log(const std::string msg, const std::string log_level) {
  if(CORBA::is_nil(message_writer.in())) return -1;

  Logger::Message pub;
  pub.text = msg;
  pub.log_level = log_level;

  writer_->write(pub, DDS::HANDLE_NIL);
  return 0;
}


