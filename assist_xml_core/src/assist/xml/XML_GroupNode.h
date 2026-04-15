#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>
#include <assist/xml/XML_BaseConnectable.h>

namespace assist::xml {

namespace XML_GroupNode {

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
//            steal_exported_attributes(group,d,child);
        }
        datanode->bind(group);
    }

    //other
    for (auto n : nodes) {
        TreeElement * child = parent->addChild(n->getClassName());
        xml::XMLSaveFactory::invoke(n,child);
//        steal_exported_attributes(group,n,child);
    }

    for (auto p:group->inputProxies()) XML_Context::write_proxy_connection(group,parent,p);
    for (auto p:group->outputProxies()) XML_Context::write_proxy_connection(group,parent,p);
    for (auto m:group->inputLinkMultiplex()) XML_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->inputSignalMultiplex()) XML_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputLinkMultiplex()) XML_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputSignalMultiplex()) XML_Context::write_mplex_connection(group,parent,m);

    parent->bind(group);
    return true;
}

static bool load(core::GroupNode * group, TreeElement * parent) {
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

    //Here we need to read exports (proxy and multiplex)
    for (auto p : group->inputProxies()) {
        if (!p->isMultiplex()) XML_Context::read_connection_attribute(group->getParent(), p, parent->Attribute(p->getName()));
        else XML_Context::read_connection_attribute(group->getParent(), p, parent->Attribute(p->getMultiplex()->getName()));
    }

    for (auto p : group->outputProxies()) {
        if (!p->isMultiplex()) XML_Context::read_connection_attribute(group->getParent(), p, parent->Attribute(p->getName()));
        else XML_Context::read_connection_attribute(group->getParent(), p, parent->Attribute(p->getMultiplex()->getName()));
    }

    //Read params at end
    XML_ParamsContainer::load(group,parent);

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
