#pragma once

#include <assist/core/model/links/Params.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/SaveStatus.h>

namespace assist::xml {


namespace XML_ParamsContainer {

    bool save(core::ParamsContainer * c, TreeElement * component) {
        for (auto it=c->getParams().cbegin();it!=c->getParams().cend();it++)
            xml::XMLSaveFactory::invoke(*it,component);

        return true;
    }

    bool load(core::ParamsContainer * container, TreeElement * parent) {
        auto it=parent->attributes().begin();
        while (it!=parent->attributes().end()) {
            if (auto res = container->getParam(it->first)) {
                xml::XMLLoadFactory::invoke(res,parent);
                it = parent->delAttribute(it);
            } else {
                it++;
            }
        }
        return true;
    }

//    static void initPlugin(void) __attribute__((constructor));
//    static void initPlugin(void) {
//        XMLFactory::add<core::ParamsContainer>(&save,&load);
//    }

}


namespace XML_BaseLinkContainer {


    bool save(core::BaseLinkContainer * l, TreeElement * data) {
        for (unsigned i=0;i<l->getInputLinks().size();i++) xml::XMLSaveFactory::invoke(l->getInputLinks()[i],data);
        for (unsigned i=0;i<l->getDataListInputs().size();i++) xml::XMLSaveFactory::invoke(l->getDataListInputs()[i],data);
        for (unsigned i=0;i<l->getDataOuts().size();i++) xml::XMLSaveFactory::invoke(l->getDataOuts()[i],data);
        for (unsigned i=0;i<l->getInOutputLinks().size();i++) xml::XMLSaveFactory::invoke(l->getInOutputLinks()[i],data);
        for (unsigned i=0;i<l->getOutputLinks().size();i++) xml::XMLSaveFactory::invoke(l->getOutputLinks()[i],data);
//        for (unsigned i=0;i<l->getOutputSignals().size();i++) xml::XMLSaveFactory::invoke(l->getOutputSignals()[i],data);

        return true;
    }

    bool load(core::BaseLinkContainer * link, TreeElement * parent) {
        auto it=parent->attributes().begin();

        while (it!=parent->attributes().end()) {
            if (auto res = link->getInputLink(it->first)) {
                xml::XMLLoadFactory::invoke(res,parent);
                it = parent->delAttribute(it);
            } else if (auto res = link->getOutputLink(it->first)) {
                xml::XMLLoadFactory::invoke(res,parent);
                it = parent->delAttribute(it);
            } else if (auto res = link->getInOutputLink(it->first)) {
                xml::XMLLoadFactory::invoke(res,parent);
                it = parent->delAttribute(it);
//            } else if (auto res = link->getOutputSignal(it->first)) {
//                xml::XMLLoadFactory::invoke(res,parent);
//                it = parent->delAttribute(it);
            } else if (auto res = link->getDataListInput(it->first)) {
                xml::XMLLoadFactory::invoke(res,parent);
                it = parent->delAttribute(it);
            } else if (auto res = link->getDataOut(it->first)) {
                xml::XMLLoadFactory::invoke(res,parent);
                it = parent->delAttribute(it);
            } else {
                it++;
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


            for (unsigned j=0;j<task->getPolicy()->get_requirements().size();j++) {
                xml::XMLSaveFactory::invoke(task->getPolicy()->get_requirements()[j],parent);
            }

            for (unsigned j=0;j<task->getPolicy()->get_inputs().size();j++) {
                xml::XMLSaveFactory::invoke(task->getPolicy()->get_inputs()[j],parent);
            }
        }
        return true;
    }

    bool load(core::TaskContainer * node, TreeElement * parent) {
        for (unsigned i=0;i<node->getTasks().size();i++) {
            auto task = node->getTasks()[i];
            for (unsigned j=0;j<task->getPolicy()->get_requirements().size();j++) {
                if (! xml::XMLLoadFactory::invoke(task->getPolicy()->get_requirements()[j],parent)) return false;
            }

            for (unsigned j=0;j<task->getPolicy()->get_inputs().size();j++) {
                if (! xml::XMLLoadFactory::invoke(task->getPolicy()->get_inputs()[j],parent)) return false;
            }
        }
        return true;
    }

}


}

