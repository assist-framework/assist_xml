#pragma once

#include <assist/core/model/BaseData.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/treeio/binding/TreeIO_BaseNode.h>
#include <assist/treeio/binding/TreeIO_ConnectionLoading.h>
#include <assist/treeio/SaveStatus.h>

namespace assist::treeio {

namespace TreeIO_BaseDataNode {

    std::string save_value(core::BaseData * c) {
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return "";

        if (SaveStatus * s = c->internalData().get<SaveStatus>()) {
            std::ostringstream is;
            if (s->save(c,is)) return is.str();
            else return "";
        }

        if (c->getNbModification() == 0) return "";
        return value;
    }

    static void save_value(core::BaseDataNode * c, TreeElement * parent) {
        std::string link = c->getLinked() ? "" : save_value(c);

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getContainerContext())) {
            if (auto p = node->findExportedAsInput(c)) {
                link = std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();
                }
            }
            if (auto p = node->findExportedAsOutput(c)) {
                if (!link.empty()) link+= ";";
                link = std::string("#out:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}out:") + m->getName();
                }
            }
        }

        if (c->getLinked()) {
            //Connection in context
            BaseConnectionLoading::appendPathToOutput(link,c->getConnectableOwner()->getContainerContext(),c->getLinked());
        }

        if (! link.empty())
            parent->addAttribute("value",link)->bind(c);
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

        return TreeIO_ParamsContainer::save(c,data);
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
                    parent->getRoot()->add_connection(BaseConnectionLoading::SPtr(new ConnectionLoading(data,data->getContainerContext(), attr->get())));
                } else {
                    std::string value(attr->get());
                    data->internalData().get_or_create<SaveStatus>(value, SaveStatus::MODE_NORMAL);
                    data->setValueString(value.c_str());
                }
                attr->bind(data);
            }
        }

        TreeIO_ParamsContainer::load(data,parent);

        for (auto attr : parent->attributes()) {
            std::cerr << "[TreeIOLoader] " << core::helper::NameDecoder::decodeFullClassName(typeid(*data)) << " has no attribute " << attr->Value() << std::endl;
        }

        parent->bind(data);
        return true;
    }

    static bool connect(core::BaseDataNode * data, core::BaseConnectable * c, std::stringstream  & error) {
        if (auto * node = dynamic_cast<core::BaseDataSignal*>(c)) {

            if (auto * fc = dynamic_cast<core::DataForceCast*>(c)) {
                fc->setForceCast(data->getDataTypeInfo());
                data->connect(fc);
                fc->clearForceCast();
            } else {
                data->connect(node);//->connect(&node->signal_modification);
            }

            if (data->isConnected(node)) return true;
            error << "Cannot connect data " << data->getName() << " with " << node->getName();
        } else {
            error << c->getName() << " core::BaseDataNode can only be connected to BaseDataSignal. Provided link to : " << core::helper::NameDecoder::decodeClassName(typeid(*c)) << " " << c->getName();
        }
        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataNode>(&load);
        TreeIOSaveFactory::add<core::BaseDataNode>(&save);
        TreeIOConnectFactory::add<core::BaseDataNode>(&connect);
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

