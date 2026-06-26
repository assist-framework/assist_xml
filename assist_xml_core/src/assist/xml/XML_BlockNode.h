#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/BlockNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>
#include <assist/xml/XML_BaseConnectable.h>
#include <assist/xml/XML_BaseNode.h>

namespace assist::xml {

namespace XML_BlockNode {


static bool save(core::BlockNode * group, TreeElement * parent) {
    // XML_ParamsContainer::save(group,parent);

    XML_BaseNode::save(group,parent);


    for (auto p:group->inputProxies()) XML_Context::write_proxy_connection(group,parent,p);
    for (auto p:group->outputProxies()) XML_Context::write_proxy_connection(group,parent,p);
    for (auto m:group->inputLinkMultiplex()) XML_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->inputSignalMultiplex()) XML_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputLinkMultiplex()) XML_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputSignalMultiplex()) XML_Context::write_mplex_connection(group,parent,m);

    parent->bind(group);
    return true;
}


static bool load(core::BlockNode * group, TreeElement * parent) {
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
    // XML_ParamsContainer::load(group,parent);

    XML_BaseNode::load(group,parent);


    parent->bind(group);
    return true;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    XMLLoadFactory::add<core::BlockNode>(&load);
    XMLSaveFactory::add<core::BlockNode>(&save);
}
}

}
