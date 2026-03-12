#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

namespace XML_GroupNode {

    void steal_attribute(TreeElement * parent,TreeElement * child,core::BaseConnectable * c, const std::string & export_name) {


        //copy value of attribute in group node
        if (auto attr = child->Attribute(c->getName())) {
            auto ga = parent->addAttribute(c->getName(),attr->get());
            ga->bind(c);
            attr->set(export_name);
        } else if (auto attr = child->Attribute("value")) {
            auto ga = parent->addAttribute(c->getName(),attr->get());
            ga->bind(c);
            attr->set(export_name);
        }
    }

    void steal_exported_attributes(core::GroupNode * group, TreeElement * parent,core::BaseNode* node,TreeElement * child) {
        for (auto c : node->getConnectable()) {
            core::BaseNodeContext::InputProxy * in_prox = NULL;
            core::BaseNodeContext::OutputProxy * out_prox = NULL;

            for (auto prox : group->inputProxies()) {
                if (prox->getConnectable() == c) {
                    in_prox = prox;
                    break;
                }
            }

            for (auto prox : group->outputProxies()) {
                if (prox->getConnectable() == c) {
                    out_prox = prox;
                    break;
                }
            }

            if (in_prox || out_prox) {
                if (in_prox && out_prox) {
                    if (in_prox->getName() == out_prox->getName()) steal_attribute(parent,child,c,std::string("#inout:") + in_prox->getName());
                    else steal_attribute(parent,child,c,std::string("#in:") + in_prox->getName() + " #out:" + out_prox->getName());
                }
                else if (in_prox)  steal_attribute(parent,child,c,std::string("#in:") + in_prox->getName());
                else if (out_prox) steal_attribute(parent,child,c,std::string("#out:") + out_prox->getName());
            }
        }
    }



    static bool save(core::GroupNode * group, TreeElement * parent) {
        XML_ParamsContainer::save(group,parent);

        std::unordered_set<core::BaseDataNode*> data;
        std::unordered_set<core::BaseNode*> nodes;
        for (auto c : group->getNodes()) {
            if (auto d = dynamic_cast<core::BaseDataNode*>(c)) data.insert(d);
            else nodes.insert(c);
        }

        if (data.size()) {
            TreeElement * datanode = parent->addChild("DataNode");
            for (auto d : data) {
                TreeElement * child = datanode->addChild(d->getClassName());
                xml::XMLSaveFactory::invoke(d,child);
                steal_exported_attributes(group,parent,d,child);
            }
            datanode->bind(group);
       }

        //other
        for (auto n : nodes) {
            TreeElement * child = parent->addChild(n->getClassName());
            xml::XMLSaveFactory::invoke(n,child);
            steal_exported_attributes(group,parent,n,child);
        }

        parent->bind(group);
        return true;
    }


    static bool load(core::GroupNode * group, TreeElement * parent) {
        XML_ParamsContainer::load(group,parent);

        //Second pass (creation of data)
        for (auto e : parent->childs()) {
            if(std::string(e->Value()) == std::string("DataNode")) {
                for (auto ej : e->childs()) {
                    XML_Context::load_data(group,ej);
                }
                e->bind(group);
            }
        }

        //Last pass (creation of every node)
        for (auto e : parent->childs()) {
            XML_Context::load_node(group,e);
        }
        parent->bind(group);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::GroupNode>(&load);
        XMLSaveFactory::add<core::GroupNode>(&save);
    }
}

}
