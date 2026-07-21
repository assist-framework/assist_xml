#pragma once

#include <assist/ast/AstFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/ast/binding/AST_Context.h>
#include <assist/ast/binding/AST_Container.h>
#include <assist/ast/binding/AST_BaseConnectable.h>

namespace assist::ast {

namespace AST_GroupNode {

static bool save(core::GroupNode * group, AstElement * elmt) {
    AstContextElement * root = elmt->as<AstContextElement>();
    if (!root) return false;

    AST_ParamsContainer::save(group,root);

    std::unordered_set<core::BaseDataNode*> data;
    std::unordered_set<core::BaseNode*> nodes;
    for (auto c : group->getNodes()) {
        if (auto d = dynamic_cast<core::BaseDataNode*>(c)) data.insert(d);
        else nodes.insert(c);
    }

    if (data.size()) {
        AstElement * datanode = parent->addChild("DataNode");
        for (auto d : data) {
            AstElement * child = datanode->addChild(d->getClassName());
            AstSaveFactory::invoke(d,child);
//            steal_exported_attributes(group,d,child);
        }
        datanode->bind(group);
    }

    //other
    for (auto n : nodes) {
        AstElement * child = parent->addChild(n->getClassName());
        AstSaveFactory::invoke(n,child);
//        steal_exported_attributes(group,n,child);
    }

    for (auto p:group->inputProxies()) AST_Context::write_proxy_connection(group,parent,p);
    for (auto p:group->outputProxies()) AST_Context::write_proxy_connection(group,parent,p);
    for (auto m:group->inputLinkMultiplex()) AST_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->inputSignalMultiplex()) AST_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputLinkMultiplex()) AST_Context::write_mplex_connection(group,parent,m);
    for (auto m:group->outputSignalMultiplex()) AST_Context::write_mplex_connection(group,parent,m);

    parent->bind(group);
    return true;
}

static bool load(core::GroupNode * group, AstElement * parent) {
    //Second pass (creation of data)
    for (auto e : parent->childs()) {
        if(std::string(e->Value()) == std::string("DataNode")) {
            for (auto ej : e->childs()) {
                AST_Context::load_data(group,ej);
            }
            e->bind(group);
        }
    }

    //Last pass (creation of every node)
    for (auto e : parent->childs()) {
        AST_Context::load_node(group,e);
    }

    //Here we need to read exports (proxy and multiplex)
    for (auto p : group->inputProxies()) {
        if (!p->isMultiplex()) AST_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getName()));
        else AST_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getMultiplex()->getName()));
    }

    for (auto p : group->outputProxies()) {
        if (!p->isMultiplex()) AST_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getName()));
        else AST_Context::read_connection_attribute(group->getParent(), p, parent->getRoot(), parent->Attribute(p->getMultiplex()->getName()));
    }

    //Read params at end
    AST_ParamsContainer::load(group,parent);

    parent->bind(group);
    return true;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    AstLoadFactory::add<core::GroupNode>(&load);
    AstSaveFactory::add<core::GroupNode>(&save);
}

}

}
