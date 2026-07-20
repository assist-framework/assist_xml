#pragma once

#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/model/nodes/BlockNode.h>
#include <assist/treeio/binding/TreeIO_Context.h>
#include <assist/treeio/binding/TreeIO_Container.h>
#include <assist/treeio/binding/TreeIO_BaseConnectable.h>
#include <assist/treeio/binding/TreeIO_BaseNode.h>

namespace assist::treeio {

namespace TreeIO_BlockNode {

static bool save(core::BlockNode * group, TreeElement * parent) {
    // TreeIO_ParamsContainer::save(group,parent);

    TreeIO_BaseNode::save(group,parent);


    for (auto p:group->inputProxies()) TreeIO_Context::write_proxy_connection(group,parent,p);
    for (auto p:group->outputProxies()) TreeIO_Context::write_proxy_connection(group,parent,p);
    for (auto m:group->inputLinkMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->inputSignalMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputLinkMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputSignalMultiplex()) TreeIO_Context::write_mplex_connection(group,parent,m);

    parent->bind(group);
    return true;
}


static bool load(core::BlockNode * group, TreeElement * parent) {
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
    // TreeIO_ParamsContainer::load(group,parent);

    TreeIO_BaseNode::load(group,parent);

    parent->bind(group);
    return true;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    TreeIOLoadFactory::add<core::BlockNode>(&load);
    TreeIOSaveFactory::add<core::BlockNode>(&save);
}
}

}
