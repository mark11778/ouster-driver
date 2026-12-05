#pragma once

#include "MessageTypeSupportImpl.h"
#include <dds/DCPS/Service_Participant.h>
#include <dds/DCPS/Marked_Default_Qos.h>
#include <dds/DCPS/RTPS/RtpsDiscovery.h>
#include <dds/DCPS/StaticIncludes.h>

#include <string>

class DDS_par {
public:
    explicit DDS_par(DDS::DomainParticipantFactory_var dpf)
        : dpf_(dpf)
    {}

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
