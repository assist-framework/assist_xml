#pragma once

#include <assist/core/model/links/Params.h>
#include <assist/treeio/TreeIOFactory.h>

namespace assist::treeio {

namespace TreeIO_ParamsContainer {

    bool save(core::ParamsContainer * c, TreeElement * component) {
        for (auto p : c->getParams())
            TreeIOSaveFactory::invoke(p,component);

        return true;
    }

    bool load(core::ParamsContainer * container, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if (auto res = container->getParam(attr->Value())) {
                TreeIOLoadFactory::invoke(res,parent);
            }
        }
        return true;
    }

   static void initPlugin(void) __attribute__((constructor));
   static void initPlugin(void) {
       TreeIOLoadFactory::add<core::ParamsContainer>(&load);
       TreeIOSaveFactory::add<core::ParamsContainer>(&save);
   }

}


namespace TreeIO_BaseLinkContainer {


    bool save(core::BaseLinkContainer * l, TreeElement * data) {
        for (unsigned i=0;i<l->getInputLinks().size();i++) TreeIOSaveFactory::invoke(l->getInputLinks()[i],data);
        for (unsigned i=0;i<l->getOutputLinks().size();i++) TreeIOSaveFactory::invoke(l->getOutputLinks()[i],data);
        for (unsigned i=0;i<l->getInOutputLinks().size();i++) TreeIOSaveFactory::invoke(l->getInOutputLinks()[i],data);
        for (unsigned i=0;i<l->getListInputs().size();i++) TreeIOSaveFactory::invoke(l->getListInputs()[i],data);
        for (unsigned i=0;i<l->getListOutputs().size();i++) TreeIOSaveFactory::invoke(l->getListOutputs()[i],data);
        for (unsigned i=0;i<l->getDataIn().size();i++) TreeIOSaveFactory::invoke(l->getDataIn()[i],data);
        for (unsigned i=0;i<l->getDataOut().size();i++) TreeIOSaveFactory::invoke(l->getDataOut()[i],data);
//        for (unsigned i=0;i<l->getOutputSignals().size();i++) TreeIOSaveFactory::invoke(l->getOutputSignals()[i],data);

        return true;
    }

    bool load(core::BaseLinkContainer * link, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if(auto res = link->getLink(attr->Value())) {
                TreeIOLoadFactory::invoke(res,parent);
            } else if (auto res = link->findDataOut(attr->Value())) {
                TreeIOLoadFactory::invoke(res,parent);
//            } else if (auto res = link->getOutputSignal(it->first)) {
//                TreeIOLoadFactory::invoke(res,parent);
//                it = parent->delAttribute(it);
            } else if (auto res = link->findDataIn(attr->Value())) {
                TreeIOLoadFactory::invoke(res,parent);
                //            } else if (auto res = link->getOutputSignal(it->first)) {
                //                TreeIOLoadFactory::invoke(res,parent);
                //                it = parent->delAttribute(it);
            }
        }

        return true;
    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        TreeIOFactory::add<core::BaseLinkContainer>(&save,&load);
//    }
}


namespace TreeIO_TaskContainer {

    bool save(core::TaskContainer * node, TreeElement * parent) {
        for (unsigned i=0;i<node->getTasks().size();i++) {
            auto task = node->getTasks()[i];


            // for (unsigned j=0;j<task->get_requirements().size();j++) {
            //     TreeIOSaveFactory::invoke(task->get_requirements()[j],parent);
            // }

            for (auto in : task->get_inputs()) {
                TreeIOSaveFactory::invoke(in,parent);
            }

            for (auto out : task->getOutputSignals()) {
                TreeIOSaveFactory::invoke(out,parent);
            }
        }
        return true;
    }

    bool load(core::TaskContainer * node, TreeElement * parent) {
        for (unsigned i=0;i<node->getTasks().size();i++) {
            auto task = node->getTasks()[i];
            // for (unsigned j=0;j<task->get_requirements().size();j++) {
            //     if (! TreeIOLoadFactory::invoke(task->get_requirements()[j],parent)) return false;
            // }

            for (auto in : task->get_inputs()) {
                if (! TreeIOLoadFactory::invoke(in,parent)) return false;
            }

            for (auto out : task->getOutputSignals()) {
                if (! TreeIOLoadFactory::invoke(out,parent)) return false;
            }
        }
        return true;
    }

}

}

