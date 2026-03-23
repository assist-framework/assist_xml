#pragma once

#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XML_BaseNode.h>
#include <assist/xml/XML_ConnectionLoading.h>
#include <assist/xml/SaveStatus.h>

namespace assist::xml {

namespace XML_BaseDataNode {

    static void save_value(core::BaseDataNode * c, TreeElement * parent) {
        if (auto link = dynamic_cast<core::BaseConnectable*>(c->getLinked())) {
            std::string path = BaseConnectionLoading::getPath(link);
            parent->addAttribute("value",path)->bind(c);
        } else if (auto s = c->internalData().get<SaveStatus>()) {
            parent->addAttribute("value",s->getLoadedStringValue())->bind(c);
        } else {
            if (c->hasFlag(core::BaseDataNode::NO_SAVE)) return;
            if (c->getNbModification() == 0) return;
            std::string value = c->getValueString();
            if (value == c->getDefaultValueString()) return;
            parent->addAttribute("value",value)->bind(c);
        }
    }

    static bool save(core::BaseDataNode * c, TreeElement * data) {
        if (! std::string(c->getTemplateName()).empty()) {
            data->addAttribute("template",c->getTemplateName())->bind(c);
        }

        if (! std::string(c->getNamespaceName()).empty()) {
            data->addAttribute("namespace",c->getNamespaceName())->bind(c);
        }

        save_value(c,data);

        data->bind(c);

        return XML_ParamsContainer::save(c,data);
    }

    core::BaseConnectable * getConnectableObject(core::BaseDataNode * c,const std::string & name) {
        if (core::BaseDataNode * link = dynamic_cast<core::BaseDataNode *>(c)) {
            if (name == "value") return link;
            if (name == link->getName()) return link;
        }

        return NULL;
    }


    static bool load(core::BaseDataNode * data, TreeElement * parent) {
        if (auto attr = parent->Attribute("namespace")) attr->bind(data);
        if (auto attr = parent->Attribute("template")) attr->bind(data);

        for (auto attr : parent->attributes()) {
            if (attr->Value() == "value") {
                if (attr->get()[0] == BaseConnectionLoading::linkStr()[0]) { //steal_connections
                    parent->getRoot()->add_connection(BaseConnectionLoading::SPtr(new ConnectionLoading(data,attr->get())));
                } else {
                    std::string value(attr->get());
                    data->internalData().get_or_create<SaveStatus>(value, SaveStatus::MODE_NORMAL);
                    data->setValueString(value.c_str());
                }
                attr->bind(data);
            }
        }

        XML_ParamsContainer::load(data,parent);

        for (auto attr : parent->attributes()) {
            std::cerr << "[XMLLoader] " << core::helper::NameDecoder::decodeFullClassName(typeid(*data)) << " has no attribute " << attr->Value() << std::endl;
        }

        parent->bind(data);
        return true;
    }

    static bool connect(core::BaseDataNode * data, core::BaseConnectable * c, std::stringstream  & error) {
        if (auto * node = dynamic_cast<core::BaseDataSignal*>(c)) {
            data->connect(node);//->connect(&node->signal_modification);
            if (data->isConnected(node)) return true;

            error << "Cannot connect " << data->getName() << " with " << node->getName();
        } else {
            error << "core::TaskInput_BaseConnectable can only be connected to BaseDataSignal. Provided link to : " << core::helper::NameDecoder::decodeClassName(typeid(*c));
        }
        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataNode>(&load);
        XMLSaveFactory::add<core::BaseDataNode>(&save);
        XMLConnectFactory::add<core::BaseDataNode>(&connect);
    }
}



// void load_value(helper::TreeElement * e) {
//     m_loaded = e;

//     if (e->Attribute("value")) {
//         std::stringstream ss(e->Attribute("value"));
//         ss >> this->beginEdit();
//         endEdit();
//     } if (e->childs().size() == 1) {
//         if (e->childs()[0]->Value() != "Value") {
//             std::cerr << "Error loading of DataNode can only have one child named Value " << std::endl;
//             return;
//         }
//         if (e->childs()[0]->Attribute("value") == NULL) {
//             std::cerr << "Error loading of Value of DataNode needs one attribute named value " << std::endl;
//             return;
//         }

//         std::stringstream ss(e->childs()[0]->Attribute("value"));
//         ss >> this->beginEdit();
//         endEdit();
//     }
// }

}

