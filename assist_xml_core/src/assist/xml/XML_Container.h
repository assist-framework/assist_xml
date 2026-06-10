#pragma once

#include <assist/core/model/links/Params.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

namespace XML_ParamsContainer {

    bool save(core::ParamsContainer * c, TreeElement * component) {
        for (auto p : c->getParams())
            xml::XMLSaveFactory::invoke(p,component);

        return true;
    }

    bool load(core::ParamsContainer * container, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if (auto res = container->getParam(attr->Value())) {
                xml::XMLLoadFactory::invoke(res,parent);
            }
        }
        return true;
    }

   static void initPlugin(void) __attribute__((constructor));
   static void initPlugin(void) {
       XMLLoadFactory::add<core::ParamsContainer>(&load);
       XMLSaveFactory::add<core::ParamsContainer>(&save);
   }

}


namespace XML_BaseLinkContainer {


    bool save(core::BaseLinkContainer * l, TreeElement * data) {
        for (unsigned i=0;i<l->getInputLinks().size();i++) xml::XMLSaveFactory::invoke(l->getInputLinks()[i],data);
        for (unsigned i=0;i<l->getOutputLinks().size();i++) xml::XMLSaveFactory::invoke(l->getOutputLinks()[i],data);
        for (unsigned i=0;i<l->getInOutputLinks().size();i++) xml::XMLSaveFactory::invoke(l->getInOutputLinks()[i],data);
        for (unsigned i=0;i<l->getListInputs().size();i++) xml::XMLSaveFactory::invoke(l->getListInputs()[i],data);
        for (unsigned i=0;i<l->getListOutputs().size();i++) xml::XMLSaveFactory::invoke(l->getListOutputs()[i],data);
        for (unsigned i=0;i<l->getDataIn().size();i++) xml::XMLSaveFactory::invoke(l->getDataIn()[i],data);
        for (unsigned i=0;i<l->getDataOut().size();i++) xml::XMLSaveFactory::invoke(l->getDataOut()[i],data);
//        for (unsigned i=0;i<l->getOutputSignals().size();i++) xml::XMLSaveFactory::invoke(l->getOutputSignals()[i],data);

        return true;
    }

    bool load(core::BaseLinkContainer * link, TreeElement * parent) {
        for (auto attr : parent->attributes()) {
            if(auto res = link->getLink(attr->Value())) {
                xml::XMLLoadFactory::invoke(res,parent);
            } else if (auto res = link->findDataOut(attr->Value())) {
                xml::XMLLoadFactory::invoke(res,parent);
//            } else if (auto res = link->getOutputSignal(it->first)) {
//                xml::XMLLoadFactory::invoke(res,parent);
//                it = parent->delAttribute(it);
            } else if (auto res = link->findDataIn(attr->Value())) {
                xml::XMLLoadFactory::invoke(res,parent);
                //            } else if (auto res = link->getOutputSignal(it->first)) {
                //                xml::XMLLoadFactory::invoke(res,parent);
                //                it = parent->delAttribute(it);
            }
        }

        return true;
    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        XMLFactory::add<core::BaseLinkContainer>(&save,&load);
//    }
}


namespace XML_TaskContainer {

    bool save(core::TaskContainer * node, TreeElement * parent) {
        for (unsigned i=0;i<node->getTasks().size();i++) {
            auto task = node->getTasks()[i];


            // for (unsigned j=0;j<task->get_requirements().size();j++) {
            //     xml::XMLSaveFactory::invoke(task->get_requirements()[j],parent);
            // }

            for (auto in : task->get_inputs()) {
                xml::XMLSaveFactory::invoke(in,parent);
            }

            for (auto out : task->getOutputSignals()) {
                xml::XMLSaveFactory::invoke(out,parent);
            }
        }
        return true;
    }

    bool load(core::TaskContainer * node, TreeElement * parent) {
        for (unsigned i=0;i<node->getTasks().size();i++) {
            auto task = node->getTasks()[i];
            // for (unsigned j=0;j<task->get_requirements().size();j++) {
            //     if (! xml::XMLLoadFactory::invoke(task->get_requirements()[j],parent)) return false;
            // }

            for (auto in : task->get_inputs()) {
                if (! xml::XMLLoadFactory::invoke(in,parent)) return false;
            }

            for (auto out : task->getOutputSignals()) {
                if (! xml::XMLLoadFactory::invoke(out,parent)) return false;
            }
        }
        return true;
    }

}

}

