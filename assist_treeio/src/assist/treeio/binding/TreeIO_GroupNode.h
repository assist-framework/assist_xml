#pragma once

#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/treeio/binding/TreeIO_Context.h>
#include <assist/treeio/binding/TreeIO_Container.h>
#include <assist/treeio/binding/TreeIO_BaseConnectable.h>

namespace assist::treeio {

namespace TreeIO_GroupNode {

static bool save(core::GroupNode * group, TreeElement * parent) {
    TreeIO_ParamsContainer::save(group,parent);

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
            TreeIOSaveFactory::invoke(d,child);
//            steal_exported_attributes(group,d,child);
        }
        datanode->bind(group);
    }

    //other
    for (auto n : nodes) {
        TreeElement * child = parent->addChild(n->getClassName());
        TreeIOSaveFactory::invoke(n,child);
//        steal_exported_attributes(group,n,child);
    }

    for (auto p:group->inputProxies()) TreeIO_Context::write_proxy_connection(group,parent,p);
    for (auto p:group->outputProxies()) TreeIO_Context::write_proxy_connection(group,parent,p);
    for (auto m:group->inputLinkMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->inputSignalMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputLinkMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputSignalMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);

    parent->bind(group);
    return true;
}

static bool load(core::GroupNode * group, TreeElement * parent) {
    //Second pass (creation of data)
    for (auto e : parent->childs()) {
        if(std::string(e->Value()) == std::string("DataNode")) {
            for (auto ej : e->childs()) {
                TreeIO_Context::load_data(group,ej);
            }
            e->bind(group);
        }
    }

    //Last pass (creation of every node)
    for (auto e : parent->childs()) {
        TreeIO_Context::load_node(group,e);
    }

    //Here we need to read exports (proxy and multiplex)
    for (auto p : group->inputProxies()) {
        if (!p->isMultiplex()) TreeIO_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getName()));
        else TreeIO_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getMultiplex()->getName()));
    }

    for (auto p : group->outputProxies()) {
        if (!p->isMultiplex()) TreeIO_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getName()));
        else TreeIO_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getMultiplex()->getName()));
    }

    //Read params at end
    TreeIO_ParamsContainer::load(group,parent);

    parent->bind(group);
    return true;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    TreeIOLoadFactory::add<core::GroupNode>(&load);
    TreeIOSaveFactory::add<core::GroupNode>(&save);
}
}

}
