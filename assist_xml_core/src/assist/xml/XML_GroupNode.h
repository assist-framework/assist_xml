#pragma once

#include <assist/xml/XMLFactory.h>
#include <assist/core/model/nodes/GroupNode.h>
#include <assist/xml/XML_Context.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

namespace XML_GroupNode {

void write_proxy_connection(core::GroupNode * group, TreeElement * child,core::InputProxy * p) {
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
                auto p_out = node_ctx->findExportedAsOutput(c);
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

void write_proxy_connection(core::GroupNode * group, TreeElement * child,core::OutputProxy * p) {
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
                auto p_in = node_ctx->findExportedAsInput(c);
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
        core::InputProxy * in_prox = group->findExportedAsInput(c);
        core::OutputProxy * out_prox = group->findExportedAsOutput(c);

        if (in_prox || out_prox) {
            if (in_prox && out_prox) {
                std::string export_value = (in_prox->getName() == out_prox->getName()) ?
                                           std::string("-inout:") + in_prox->getName() :
                                           std::string("-in:") + in_prox->getName() + ";-out:" + out_prox->getName();

                if (in_prox->isMultiplex()) export_value += std::string(";#in:") + in_prox->getMultiplex()->getName();
                if (out_prox->isMultiplex()) export_value += std::string(";#out:") + in_prox->getMultiplex()->getName();

                set_attribute_export_name(group,child,c,export_value);
                write_proxy_connection(group,parent,in_prox);
                write_proxy_connection(group,parent,out_prox);
            } else if (in_prox)  {
                std::string export_value = std::string("-in:") + in_prox->getName();
                if (in_prox->isMultiplex()) export_value += std::string(";#in:") + in_prox->getMultiplex()->getName();

                set_attribute_export_name(group,child,c,export_value);
                write_proxy_connection(group,parent,in_prox);
            } else if (out_prox) {
                std::string export_value = std::string("-out:") + out_prox->getName();
                if (out_prox->isMultiplex()) export_value += std::string(";#out:") + in_prox->getMultiplex()->getName();

                set_attribute_export_name(group,child,c,export_value);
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


static void group_load_data(core::ContainerContext * c, TreeElement * e, std::vector<AttributeElement *>& exports) {
   assist::core::BaseObjectDescription arg;

   arg.className = e->Value();
   e->readAttribute("template",arg.templateName);
   e->readAttribute("namespace",arg.namespaceName);

   core::BaseDataNode::SPtr dataNode = std::dynamic_pointer_cast<core::BaseDataNode>(core::ObjectFactory::create(&arg));
   if (! dataNode) {
       std::cerr << "Error cannot create Data with type " << arg.className << std::endl;
       return ;
   }

   c->moveNode(dataNode);

   for (auto e : e->childs(true)) { // IMPORTANT includeBinded=true
       for (auto attr : e->attributes(true)) {
           std::string v = attr->get();

           if (v.find("-in:") != std::string::npos ||
                   v.find("-out:") != std::string::npos ||
                   v.find("-inout:") != std::string::npos ||
                   v.find("#in:") != std::string::npos ||
                   v.find("#out:") != std::string::npos)
           {
               attr->bind(dataNode.get());
//               exports.push_back({e, attr->Value(), v});
           }
       }
   }

   xml::XMLLoadFactory::invoke(dataNode,e);
}

static void group_load_node(core::ContainerContext * c, TreeElement * e, std::vector<AttributeElement *>& exports) {
   assist::core::BaseObjectDescription arg;

   arg.className = e->Value();
   e->readAttribute("template",arg.templateName );
   e->readAttribute("namespace",arg.namespaceName);

   core::BaseNode::SPtr obj = core::ObjectFactory::create(&arg);

   if (obj == NULL) {
       std::cerr << "Error cannot create Task with type " << arg.className << std::endl;
       return;
   }

   c->moveNode(obj);

   xml::XMLLoadFactory::invoke(obj,e);
}

static bool load(core::GroupNode * group, TreeElement * parent) {
    XML_ParamsContainer::load(group,parent);

    std::vector<AttributeElement *> exports;


    //Second pass (creation of data)
    for (auto e : parent->childs()) {
        if(std::string(e->Value()) == std::string("DataNode")) {
            for (auto ej : e->childs()) {
                group_load_data(group,ej,exports);
            }
            e->bind(group);
        }
    }

    //Last pass (creation of every node)
    for (auto e : parent->childs()) {
        group_load_node(group,e,exports);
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
