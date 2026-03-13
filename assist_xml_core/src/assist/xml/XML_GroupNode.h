#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

namespace XML_GroupNode {

void write_proxy_connection(core::GroupNode * group, TreeElement * child,core::BaseNodeContext::InputProxy * p) {
    std::string connection_path;
    for (auto c : p->getConnectable()->connectedTo()) {
        auto dest_ctx = c->getConnectableOwner()->getContainerContext();

        if (dest_ctx == group->getParent()) { // spectific case the node is directly in the same context as the group
            if (! connection_path.empty()) connection_path+=';';
            connection_path += BaseConnectionLoading::linkStr() + XMLGetConnectablePathFactory::invoke(c);
        } else {
            auto lca = core::BaseNodeContext::findLCA(group,dest_ctx);
            if (lca != group->getParent()) continue;
            while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

            if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
                auto p_out = node_ctx->isExportedAsOutput(c);
                if (! p_out) continue;

                if (! connection_path.empty()) connection_path+=';';
                connection_path += BaseConnectionLoading::linkStr() + XMLGetConnectablePathFactory::invoke(p_out);
            }
        }
    }

    if (! connection_path.empty()) {
        child->writeAttribute(p->getName(),connection_path);
    }
}

void write_proxy_connection(core::GroupNode * group, TreeElement * child,core::BaseNodeContext::OutputProxy * p) {
    std::string connection_path;
    for (auto c : p->getConnectable()->connectedTo()) {
        auto dest_ctx = c->getConnectableOwner()->getContainerContext();

        if (dest_ctx == group->getParent()) { // spectific case the node is directly in the same context as the group
            if (! connection_path.empty()) connection_path+=';';
            connection_path += BaseConnectionLoading::linkStr() +  c->getConnectableOwner()->getName() + "." +  c->getName();
        } else {
            auto lca = core::BaseNodeContext::findLCA(group,dest_ctx);
            if (lca != group->getParent()) continue;
            while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

            if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
                auto p_in = node_ctx->isExportedAsInput(c);
                if (! p_in) continue;

                if (! connection_path.empty()) connection_path+=';';
                connection_path += BaseConnectionLoading::linkStr() +  node_ctx->getName() + "." +  p_in->getName();
            }
        }
    }

    if (! connection_path.empty()) {
        child->writeAttribute(p->getName(),connection_path);
    }
}

void set_attribute_export_name(core::GroupNode * group, TreeElement * child,core::BaseConnectable * c, std::string export_name) {
    for (auto c_to : c->connectedTo()) {
        if (c_to->getConnectableOwner()->getContainerContext() == group) {
            if (! export_name.empty()) export_name+=';';
            export_name += BaseConnectionLoading::linkStr() +  c_to->getConnectableOwner()->getName() + "." +  c_to->getName();
        }
    }

    std::cout << "EXPORT " << group->getName() << " " << c->getName() << " export " << export_name << std::endl;

    //replace data attribute by export name
    if (dynamic_cast<core::BaseDataSignal*>(c)) {
        if (auto attr = child->Attribute("value")) {
            attr->set(export_name);
        } else {
            child->writeAttribute(c->getName(),export_name);
        }
    } else {
        if (auto attr = child->Attribute(c->getName())) {
            attr->set(export_name);
        } else {
            child->writeAttribute(c->getName(),export_name);
        }
    }
}

void steal_exported_attributes(core::GroupNode * group, TreeElement * parent,core::BaseNode* node,TreeElement * child) {
    for (auto c : node->getConnectable()) {
        core::BaseNodeContext::InputProxy * in_prox = group->isExportedAsInput(c);
        core::BaseNodeContext::OutputProxy * out_prox = group->isExportedAsOutput(c);

        if (in_prox || out_prox) {
            if (in_prox && out_prox) {
                if (in_prox->getName() == out_prox->getName()) set_attribute_export_name(group,child,c,std::string("#inout:") + in_prox->getName());
                else set_attribute_export_name(group,child,c,std::string("#in:") + in_prox->getName() + ";#out:" + out_prox->getName());

                write_proxy_connection(group,parent,in_prox);
                write_proxy_connection(group,parent,out_prox);
            } else if (in_prox)  {
                set_attribute_export_name(group,child,c,std::string("#in:") + in_prox->getName());
                write_proxy_connection(group,parent,in_prox);
            } else if (out_prox) {
                set_attribute_export_name(group,child,c,std::string("#out:") + out_prox->getName());
                write_proxy_connection(group,parent,out_prox);
            }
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
