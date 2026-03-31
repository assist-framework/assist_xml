#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>
#include <assist/xml/XML_BaseConnectable.h>

namespace assist::xml {

namespace XML_GroupNode {

void write_proxy_connection_set(core::GroupNode * group, core::InputProxy * p, std::unordered_set<std::string> & connections) {
    for (auto c : p->getConnectable()->connectedTo()) {
        auto dest_ctx = c->getConnectableOwner()->getContainerContext();

        if (dest_ctx == group->getParent()) { // spectific case the node is directly in the same context as the group
            connections.insert(BaseConnectionLoading::linkStr() + XMLGetConnectablePathFactory::invoke(c));
        } else {
            auto lca = core::BaseNodeContext::findLCA(group,dest_ctx);
            if (lca != group->getParent()) continue;
            while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

            if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
                auto p_out = node_ctx->findExportedAsOutput(c);
                if (! p_out) continue;
                connections.insert(BaseConnectionLoading::linkStr() + XMLGetConnectablePathFactory::invoke(p_out));
            }
        }
    }
}

void write_proxy_connection_set(core::GroupNode * group, core::OutputProxy * p, std::unordered_set<std::string> & connections) {
    for (auto c : p->getConnectable()->connectedTo()) {
        auto dest_ctx = c->getConnectableOwner()->getContainerContext();

        if (dest_ctx == group->getParent()) { // spectific case the node is directly in the same context as the group
            connections.insert(BaseConnectionLoading::linkStr() +  c->getConnectableOwner()->getName() + "." +  c->getName());
        } else {
            auto lca = core::BaseNodeContext::findLCA(group,dest_ctx);
            if (lca != group->getParent()) continue;
            while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

            if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
                auto p_in = node_ctx->findExportedAsInput(c);
                if (! p_in) continue;
                connections.insert(BaseConnectionLoading::linkStr() +  node_ctx->getName() + "." +  p_in->getName());
            }
        }
    }
}

void write_proxy_connection(core::GroupNode * group, TreeElement * child,core::InputProxy * p) {
    if (p->isMultiplex()) return;

    std::unordered_set<std::string> links;
    write_proxy_connection_set(group,p,links);

    if (! links.empty()) {
        std::string append;
        for (auto c : links) {
            if (! append.empty()) append+=';';
            append+=c;
        }
        auto attr = child->writeAttribute(p->getName(),append);
        attr->bind(p);
    }
}

void write_proxy_connection(core::GroupNode * group, TreeElement * child,core::OutputProxy * p) {
    if (p->isMultiplex()) return;

    std::unordered_set<std::string> links;
    write_proxy_connection_set(group,p,links);

    if (! links.empty()) {
        std::string append;
        for (auto c : links) {
            if (! append.empty()) append+=';';
            append+=c;
        }
        auto attr = child->writeAttribute(p->getName(),append);
        attr->bind(p);
    }
}


void write_mplex_connection(core::GroupNode * group, TreeElement * child,core::BaseMultiplexorLinkInputAccessor * m) {
    std::unordered_set<std::string> links;

    for (auto p : group->inputProxies()) {
        if (p->getMultiplex() != m) continue;
        write_proxy_connection_set(group,p,links);
    }

    if (! links.empty()) {
        std::string append;
        for (auto c : links) {
            if (! append.empty()) append+=';';
            append+=c;
        }
        auto attr = child->writeAttribute(m->getName(),append);
        attr->bind(m);
    }
}

void write_mplex_connection(core::GroupNode * group, TreeElement * child,core::BaseMultiplexorSignalInputAccessor * m) {
    std::unordered_set<std::string> links;

    for (auto p : group->inputProxies()) {
        if (p->getMultiplex() != m) continue;
        write_proxy_connection_set(group,p,links);
    }

    if (! links.empty()) {
        std::string append;
        for (auto c : links) {
            if (! append.empty()) append+=';';
            append+=c;
        }
        auto attr = child->writeAttribute(m->getName(),append);
        attr->bind(m);
    }
}

void write_mplex_connection(core::GroupNode * group, TreeElement * child,core::BaseMultiplexorLinkOutputAccessor * m) {
    std::unordered_set<std::string> links;

    for (auto p : group->outputProxies()) {
        if (p->getMultiplex() != m) continue;
        write_proxy_connection_set(group,p,links);
    }

    if (! links.empty()) {
        std::string append;
        for (auto c : links) {
            if (! append.empty()) append+=';';
            append+=c;
        }
        auto attr = child->writeAttribute(m->getName(),append);
        attr->bind(m);
    }
}

void write_mplex_connection(core::GroupNode * group, TreeElement * child,core::BaseMultiplexorSignalOutputAccessor * m) {
    std::unordered_set<std::string> links;

    for (auto p : group->outputProxies()) {
        if (p->getMultiplex() != m) continue;
        write_proxy_connection_set(group,p,links);
    }

    if (! links.empty()) {
        std::string append;
        for (auto c : links) {
            if (! append.empty()) append+=';';
            append+=c;
        }
        auto attr = child->writeAttribute(m->getName(),append);
        attr->bind(m);
    }
}


void set_attribute_export_name(core::GroupNode * group, TreeElement * child,core::BaseConnectable * c, std::string export_name) {
    for (auto c_to : c->connectedTo()) {
        if (c_to->getConnectableOwner()->getContainerContext() == group) {
            if (! export_name.empty()) export_name+=';';
            export_name += BaseConnectionLoading::linkStr() +  c_to->getConnectableOwner()->getName() + "." +  c_to->getName();
        }
    }

    //replace data attribute by export name
    if (dynamic_cast<core::BaseDataSignal*>(c)) {
        if (auto attr = child->Attribute("value")) {
            attr->set(export_name);
            // attr->bind(c);
        } else {
            auto new_attr = child->writeAttribute(c->getName(),export_name);
            new_attr->bind(c);
        }
    } else {
        if (auto attr = child->Attribute(c->getName())) {
            attr->set(export_name);
            // attr->bind(c);
        } else {
            auto new_attr = child->writeAttribute(c->getName(),export_name);
            new_attr->bind(c);
        }
    }
}

//void steal_exported_attributes(core::GroupNode * group, core::BaseNode* node,TreeElement * child) {

//    if (auto ctx = dynamic_cast<core::BaseNodeContext*>(node)){
//        for (auto in : ctx->inputProxies()) {
//            if (child->Attribute(in->getName())) continue;
//            core::InputProxy * in_prox = group->findExportedAsInput(in->getConnectable());
//            if (! in_prox) continue;
//            auto new_attr = child->writeAttribute(in->getName(),std::string("#in:") + in_prox->getName());
//            new_attr->bind(in);
//        }

//        for (auto out : ctx->outputProxies()) {
//            if (child->Attribute(out->getName())) continue;
//            core::InputProxy * out_prox = group->findExportedAsInput(out->getConnectable());
//            if (! out_prox) continue;

//            auto new_attr = child->writeAttribute(out->getName(),std::string("#out:") + out->getName());
//            new_attr->bind(out);
//        }
//    } else {
//        for (auto c : node->getConnectable()) {
//            core::InputProxy * in_prox = group->findExportedAsInput(c);
//            core::OutputProxy * out_prox = group->findExportedAsOutput(c);

//            if (in_prox)  {
//                std::string export_value = std::string("#in:") + in_prox->getName();
//                if (in_prox->isMultiplex()) export_value += std::string(";}in:") + in_prox->getMultiplex()->getName();
//                set_attribute_export_name(group,child,c,export_value);
//            }

//            if (out_prox) {
//                std::string export_value = std::string("#out:") + out_prox->getName();
//                if (out_prox->isMultiplex()) export_value += std::string(";}out:") + out_prox->getMultiplex()->getName();
//                set_attribute_export_name(group,child,c,export_value);
//            }
//        }
//    }
//}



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

    for (auto p:group->inputProxies()) write_proxy_connection(group,parent,p);
    for (auto p:group->outputProxies()) write_proxy_connection(group,parent,p);
    for (auto m:group->inputLinkMultiplex()) write_mplex_connection(group,parent,m);
    for (auto m:group->inputSignalMultiplex()) write_mplex_connection(group,parent,m);
    for (auto m:group->outputLinkMultiplex()) write_mplex_connection(group,parent,m);
    for (auto m:group->outputSignalMultiplex()) write_mplex_connection(group,parent,m);


    parent->bind(group);
    return true;
}

static void read_connection_attribute(core::ContainerContext* c, core::BaseProxy * p, AttributeElement * attr) {
    if (attr == NULL) return;

    std::string value = attr->get();
    auto tokens = read_links(p->getConnectable(),attr->getParent()->getRoot(),BaseConnectionLoading::splitLinks(value));

    if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c))
        tokens = export_connectable(p->getConnectable(),ctx,tokens);

    if (! tokens.empty()) {
        std::cerr << "[XMLLoading] " << p->getConnectable()->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
        for (auto t : tokens) std::cerr << " " << t << std::endl;
    }
    attr->bind(p);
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
        if (!p->isMultiplex()) read_connection_attribute(group->getParent(), p, parent->Attribute(p->getName()));
        else read_connection_attribute(group->getParent(), p, parent->Attribute(p->getMultiplex()->getName()));
    }

    for (auto p : group->outputProxies()) {
        if (!p->isMultiplex()) read_connection_attribute(group->getParent(), p, parent->Attribute(p->getName()));
        else read_connection_attribute(group->getParent(), p, parent->Attribute(p->getMultiplex()->getName()));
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
