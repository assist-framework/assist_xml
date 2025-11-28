#pragma once

#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/core/BaseNode.h>
#include <assist/xml/SaveStatus.h>
#include <assist/xml/core/ConnectionLoading.h>

namespace assist::xml {

namespace XML_BaseDataNode {

    static void save_value(core::BaseDataNode * c, TreeElement * parent) {
        if (auto link = dynamic_cast<core::BaseConnectable*>(c->getLinked())) {
            std::string path = BaseConnectionLoading::getPath(link);
            parent->setAttribute("value",path);
        }

        if (auto s = c->internalData().get<SaveStatus>()) {
            parent->setAttribute("value",s->getLoadedStringValue());
        } else {
            if (c->hasFlag(core::BaseDataNode::NO_SAVE)) return;
            if (c->getNbModification() == 0) return;
            std::string value = c->getValueString();
            if (value == c->getDefaultValueString()) return;
            parent->setAttribute("value",value);
        }
    }

    static bool save(core::BaseDataNode * c, TreeElement * parent) {
        // component->setAttribute(c->getName(), value);
        TreeElement * data = parent->createChild(c->getClassName());

        if (! std::string(c->getTemplateName()).empty()) data->setAttribute("template",c->getTemplateName());
        if (! std::string(c->getNamespaceName()).empty()) data->setAttribute("namespace",c->getNamespaceName());

        save_value(c,data);
        for (auto it=c->getParams().cbegin();it!=c->getParams().cend();it++) {
            xml::XMLSaveFactory::invoke(*it,data);
        }

        return true;
    }

    core::BaseConnectable * getConnectableObject(core::BaseDataNode * c,const std::string & name) {
        if (core::BaseDataNode * link = dynamic_cast<core::BaseDataNode *>(c)) {
            if (name == "value") return link;
            if (name == link->getName()) return link;
        }

        return NULL;
    }


    static bool load(core::BaseDataNode * data, TreeElement * parent) {
        for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
            if (it->first == "namespace") continue;
            if (it->first == "template") continue;

            if (it->first == "value") {
                if (it->second[0] == BaseConnectionLoading::linkStr()[0]) { //steal_connections
                    parent->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(data,it->second)));
                } else {
                    std::string value(parent->Attribute("value"));
                    data->setValueString(value.c_str());
                }
            } else if (auto p = data->getParam(it->first)) {
                xml::XMLLoadFactory::invoke(p,parent);
            } else if (auto n = getConnectableObject(data,it->first)) {
                xml::XMLLoadFactory::invoke(n,parent);
            } else {
                std::cerr << data->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << data->getName() << std::endl;
            }
        }
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataNode>(&load);
        XMLSaveFactory::add<core::BaseDataNode>(&save);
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

