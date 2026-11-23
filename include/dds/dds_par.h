#pragma once

#include "MessageTypeSupportImpl.h"
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/RTPS/RtpsDiscovery.h>
#include <dds/DCPS/StaticIncludes.h>

#include <string>

class DDS_par {
public:
    DDS_par() = default;

    virtual ~DDS_par() {
        if (!CORBA::is_nil(par_.in())) {
            par_->delete_contained_entities();

            if (!CORBA::is_nil(dpf_.in())) {
                dpf_->delete_participant(par_);
            }
        }
    }

protected:
    std::string error_;
    DDS::DomainParticipantFactory_var dpf_;
    DDS::DomainParticipant_var par_;
};
