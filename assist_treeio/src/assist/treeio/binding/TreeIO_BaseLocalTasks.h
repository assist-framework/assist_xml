#pragma once

#include <assist/core/model/Base.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/treeio/binding/TreeIO_BaseNode.h>
#include <assist/treeio/binding/TreeIO_BaseParams.h>
#include <assist/treeio/binding/TreeIO_ConnectionLoading.h>
#include <assist/treeio/binding/TreeIO_BaseConnectable.h>

namespace assist::treeio {

namespace TreeIO_BaseTaskRequirement {

    //default nothing to do...
    static bool save(core::BaseTaskRequirement * /*c*/, TreeElement * ) { return true; }
    static bool load(core::BaseTaskRequirement * /*c*/, TreeElement * ) { return true; }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseTaskRequirement>(&load);
        TreeIOSaveFactory::add<core::BaseTaskRequirement>(&save);
    }
}



namespace TreeIO_BaseTaskInput {

    //default nothing to do
    static bool save(core::BaseTaskInput* /*c*/, TreeElement * ) { return true; }
    static bool load(core::BaseTaskInput * , TreeElement * ) { return true; }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseTaskInput>(&load);
        TreeIOSaveFactory::add<core::BaseTaskInput>(&save);
    }
}

namespace TreeIO_TaskInput_BaseConnectable {

    bool save(core::TaskInput_BaseConnectable* c, TreeElement * elmt) {
        if (c == NULL) return false;

        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsInput(c)) {
                link = std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();
                }
            }
        }

        std::unordered_set<core::BaseConnectable*> connected;
        for (auto it = c->getConnectectedSignals().cbegin();it!=c->getConnectectedSignals().cend();it++) {
            if (auto owner = dynamic_cast<core::BaseConnectable*>((*it)->getOwner())) {
                connected.insert(owner);
            }
        }

        for (auto linked : connected) {
            //Connection in context
            BaseConnectionLoading::appendPathToOutput(link,c->getConnectableOwner()->getContainerContext(),linked);
        }

        if (! link.empty())
            elmt->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    bool load(core::TaskInput_BaseConnectable * c, TreeElement * component) {
        // if (c == NULL) return false;

        // auto attr = component->Attribute(c->getName());
        // if (! attr) return true;

        // std::string value = attr->get();

        // auto connections=BaseConnectionLoading::splitLinks(value);
        // if (!connections.empty()) {
        //     for (unsigned i=0;i<connections.size();i++) {
        //         component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new ConnectionLoading(c,connections[i])));
        //     }
        //     attr->bind(c);
        //     return true;
        // }

        // return false;

        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " " << t << std::endl;
        }

        attr->bind(c);
        return true;
    }


    bool isConnected(core::TaskInput_BaseConnectable * link,core::BaseDataSignal * node) {
        auto & c = link->getConnectectedSignals();
        if (c.find(&node->signal_modification) != c.cend()) return true;
        if (c.find(&node->signal_validation) != c.cend()) return true;
        if (c.find(&node->signal_invalidation) != c.cend()) return true;
        return false;
    }

    bool isConnected(core::TaskInput_BaseConnectable * link,core::BaseSignalOut* signal) {
        auto & c = link->getConnectectedSignals();
        if (c.find(signal->getSignal()) != c.cend()) return true;
        return false;
    }

    static bool connect_signal(core::TaskInput_BaseConnectable * link, core::BaseConnectable * c, std::stringstream  & error) {
        if (auto * node = dynamic_cast<core::BaseDataSignal*>(c)) {
            node->connect(link);//->connect(&node->signal_modification);
            if (isConnected(link,node)) return true;

            error << "Cannot connect task data " << link->getName() << " with " << node->getName();
        } else if (auto * pin = dynamic_cast<core::BaseSignalOut*>(c)) {
            pin->connect(link);
            if (isConnected(link,pin)) return true;

            error << "Cannot connect task signal " << link->getName() << " with " << pin->getName();
        } else {
            error << link->getName() << " core::TaskInput_BaseConnectable can only be connected to BaseDataSignal or BaseSignalOut. Provided link to : " << core::helper::NameDecoder::decodeClassName(typeid(*c)) << " " << c->getName();
        }

        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::TaskInput_BaseConnectable>(&load);
        TreeIOSaveFactory::add<core::TaskInput_BaseConnectable>(&save);
        TreeIOConnectFactory::add<core::TaskInput_BaseConnectable>(&connect_signal);
    }
}

namespace TreeIO_BaseLocalTask {

   bool save(core::BaseLocalTask* c, TreeElement * component) {
       // if (auto n = dynamic_cast<core::SimpleTaskNode*>(c)) {
       //     TreeIO_BaseNode::save(c,component);
       //     return;
       // }

       for (unsigned i=0;i<c->get_requirements().size();i++) {
           TreeIOSaveFactory::invoke(c->get_requirements()[i],component);
       }

       for (auto in : c->get_inputs()) {
           TreeIOSaveFactory::invoke(in,component);
       }

       return true;
   }

   bool load(core::BaseLocalTask * c, TreeElement * component) {
       // for (unsigned i=0;i<c->get_requirements().size();i++) {
       //     TreeIOLoadFactory::invoke(c->get_requirements()[i],component);
       // }

       for (auto in : c->get_inputs()) {
           TreeIOLoadFactory::invoke(in,component);
       }

       return true;
   }

   // static void initPlugin(void) __attribute__((constructor));
   // static void initPlugin(void) {
   //     TreeIOLoadFactory::add<core::BaseLocalTask>(&load);
   //     TreeIOSaveFactory::add<core::BaseLocalTask>(&save);
   // }
}

}

