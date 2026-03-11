#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

namespace XML_GroupNode {

    static bool save(core::GroupNode * group, TreeElement * parent) {
        XML_ParamsContainer::save(group,parent);

        std::unordered_set<core::BaseDataNode*> data;
        std::unordered_set<core::BaseNode*> nodes;
        for (auto c : group->getNodes()) {
            if (auto d = dynamic_cast<core::BaseDataNode*>(c))
                data.insert(d);
            else
                nodes.insert(c);
        }

        if (data.size()) {
            TreeElement * datanode = parent->addChild("DataNode");
            for (auto d : data) {
                xml::XMLSaveFactory::invoke(d,datanode);
            }
            datanode->bind(group);
       }

        //other
        for (auto n : nodes) {
            TreeElement * child = parent->addChild(n->getClassName());
            xml::XMLSaveFactory::invoke(n,child);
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
