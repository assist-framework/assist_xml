#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/xml/core/BaseParams.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/xml/core/BaseNode.h>
#include <assist/xml/core/ConnectionLoading.h>


namespace assist::xml {

namespace XML_BaseTaskRequirement {

    //default nothing to do...
    static bool save(core::BaseTaskRequirement * /*c*/, TreeElement * ) { return true; }
    static bool load(core::BaseTaskRequirement * /*c*/, TreeElement * ) { return true; }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseTaskRequirement>(&load);
        XMLSaveFactory::add<core::BaseTaskRequirement>(&save);
    }
}



namespace XML_BaseTaskInput {

    //default nothing to do
    static bool save(core::BaseTaskInput* /*c*/, TreeElement * ) { return true; }
    static bool load(core::BaseTaskInput * , TreeElement * ) { return true; }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseTaskInput>(&load);
        XMLSaveFactory::add<core::BaseTaskInput>(&save);
    }
}

namespace XML_TaskInput_OnBaseSignal {

    bool save(core::TaskInput_OnBaseSignal* c, TreeElement * xml) {
        if (c == NULL) return false;
        if (c->get_linked_signals().empty() && c->get_linked_datas().empty()) return true;

        std::string path;

        for (unsigned i=0;i<c->get_linked_signals().size();i++) {
            // path += xml::BaseConnectionLoading::linkStr() + c->get_linked_signals()[i]->getOwnerPath() + "." + c->get_linked_signals()[i]->getName();
            path += BaseConnectionLoading::getPath(c->get_linked_signals()[i]);
        }

        for (unsigned i=0;i<c->get_linked_datas().size();i++) {
            // path += xml::BaseConnectionLoading::linkStr() + c->get_linked_datas()[i]->getOwnerPath() + "." + c->get_linked_datas()[i]->getName();
            path += BaseConnectionLoading::getPath(c->get_linked_datas()[i]);
        }

        xml->setAttribute(c->getName(),path);
        return true;
    }

    bool load(core::TaskInput_OnBaseSignal * c, TreeElement * component) {
        if (c == NULL) return false;
        if (! component->Attribute(c->getName())) return true;

        std::string value(component->Attribute(c->getName()));

        auto connections=BaseConnectionLoading::splitLinks(value);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new SignalConnectionLoading(c,connections[i])));
            }
            component->delAttribute(c->getName());
            return true;
        }

        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::TaskInput_OnBaseSignal>(&load);
        XMLSaveFactory::add<core::TaskInput_OnBaseSignal>(&save);
    }
}

namespace XML_BaseLocalTask {

   static bool save(core::BaseLocalTask* c, TreeElement * component) {
       // if (auto n = dynamic_cast<core::SimpleTaskNode*>(c)) {
       //     XML_BaseNode::save(c,component);
       //     return;
       // }

       for (unsigned i=0;i<c->getPolicy()->get_requirements().size();i++) {
           xml::XMLSaveFactory::invoke(c->getPolicy()->get_requirements()[i],component);
       }

       for (unsigned i=0;i<c->getPolicy()->get_inputs().size();i++) {
           xml::XMLSaveFactory::invoke(c->getPolicy()->get_inputs()[i],component);
       }

       return true;
   }

   static bool load(core::BaseLocalTask * c, TreeElement * component) {
       // for (unsigned i=0;i<c->getPolicy()->get_requirements().size();i++) {
       //     xml::XMLLoadFactory::invoke(c->getPolicy()->get_requirements()[i],component);
       // }

       for (unsigned i=0;i<c->getPolicy()->get_inputs().size();i++) {
           xml::XMLLoadFactory::invoke(c->getPolicy()->get_inputs()[i],component);
       }

       return true;
   }

   // static void initPlugin(void) __attribute__((constructor));
   // static void initPlugin(void) {
   //     XMLLoadFactory::add<>(&load);
   //     XMLSaveFactory::add<>(&save);
   // }
}


}

