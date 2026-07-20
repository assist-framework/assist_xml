#pragma once

#include <assist/core/model/Context.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/model/nodes/BlockNode.h>

namespace assist::treeio {

namespace TreeIO_Context {

    void write_proxy_connection_set(core::BaseNodeContext * group, core::InputProxy * p, std::unordered_set<std::string> & connections) {
        for (auto c : p->getConnectable()->connectedTo()) {
            auto dest_ctx = c->getConnectableOwner()->getContainerContext();

            if (dest_ctx == group->getParent()) { // spectific case the node is directly in the same context as the group
                connections.insert(BaseConnectionLoading::linkStr() + TreeIOGetConnectablePathFactory::invoke(c));
            } else {
                auto lca = core::BaseNodeContext::findLCA(group,dest_ctx);
                if (lca != group->getParent()) continue;
                while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

                if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
                    auto p_out = node_ctx->findExportedAsOutput(c);
                    if (! p_out) continue;
                    connections.insert(BaseConnectionLoading::linkStr() + TreeIOGetConnectablePathFactory::invoke(p_out));
                }
            }
        }
    }

    void write_proxy_connection_set(core::BaseNodeContext * group, core::OutputProxy * p, std::unordered_set<std::string> & connections) {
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

    void write_proxy_connection(core::BaseNodeContext * group, TreeElement * child,core::InputProxy * p) {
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

    void write_proxy_connection(core::BaseNodeContext * group, TreeElement * child,core::OutputProxy * p) {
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


    void write_mplex_connection(core::BaseNodeContext * group, TreeElement * child,core::BaseMultiplexorLinkInputAccessor * m) {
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

    void write_mplex_connection(core::BaseNodeContext * group, TreeElement * child,core::BaseMultiplexorSignalInputAccessor * m) {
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

    void write_mplex_connection(core::BaseNodeContext * group, TreeElement * child,core::BaseMultiplexorLinkOutputAccessor * m) {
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

    void write_mplex_connection(core::BaseNodeContext * group, TreeElement * child,core::BaseMultiplexorSignalOutputAccessor * m) {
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


    static void read_connection_attribute(core::ContainerContext* c, core::BaseProxy * p, RootTreeElement * root, AttributeElement * attr) {
        if (attr == NULL) return;

        std::string value = attr->get();
        auto tokens = read_links(p->getConnectable(),
                                 p->getNodeContext()->getParent(),
                                 root,
                                 BaseConnectionLoading::splitLinks(value));

        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c))
            tokens = export_connectable(p->getConnectable(),ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << p->getConnectable()->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " " << t << std::endl;
        }
        attr->bind(p);
    }

    static bool save(core::Context * c, TreeElement * root) {
    //    TreeElement * root = TreeElement::create("Node");

        std::set<std::string> plugins;
        assist::core::helper::PluginRepository::getLoadedPlugins(plugins);

        //plugins
        for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
            if ((*it) == "assist_treeio") continue;

            TreeElement * plugin=root->addChild("RequiredPlugin");
            plugin->bind(assist::core::helper::PluginRepository::getHandle(*it));
            plugin->addAttribute("plugin",it->c_str())->bind(c);
        }


        //data
        if (c->getDatas().cbegin() != c->getDatas().cend()) {
            TreeElement * datanode = root->addChild("DataNode");
            for (auto d : c->getDatas()) {
                TreeElement * child = datanode->addChild(d->getClassName());
                TreeIOSaveFactory::invoke(d,child);
            }
            datanode->bind(c);
        }

        //other
        for (auto n : c->getNodes()) {
            if (dynamic_cast<core::BaseDataNode*>(n)) continue;

            TreeElement * child = root->addChild(n->getClassName());
            TreeIOSaveFactory::invoke(n,child);
        }


        root->bind(c);
        return true;
    }

    static void load_data(core::ContainerContext * c, TreeElement * e) {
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

       TreeIOLoadFactory::invoke(dataNode,e);
    }

    static void load_node(core::ContainerContext * c, TreeElement * e) {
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

       TreeIOLoadFactory::invoke(obj,e);
    }

    static bool load(core::Context * c, TreeElement * rootElement) {
        //load plugins
        for (auto e : rootElement->childs()) {
           if (e->Value() != std::string("RequiredPlugin")) continue;

           if (auto attr = e->Attribute("plugin")) {
               assist::core::helper::PluginRepository::load_plugin(attr->get());
               e->bind(assist::core::helper::PluginRepository::getHandle(attr->get()));
               attr->bind(c);
           } else if (auto attr = e->Attribute("pluginName")) {
               assist::core::helper::PluginRepository::load_plugin(attr->get());
               e->bind(assist::core::helper::PluginRepository::getHandle(attr->get()));
               attr->bind(c);
           }
        }

        //Second pass (creation of data)
        for (auto e : rootElement->childs()) {
            if(std::string(e->Value()) == std::string("DataNode")) {
                for (auto ej : e->childs()) {
                    load_data(c,ej);
                }
                e->bind(c);
            }
        }

        //Last pass (creation of every node)
        for (auto e : rootElement->childs()) {
            if (e->Value() == std::string("RequiredPlugin")) continue;
            load_node(c,e);
        }

        rootElement->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::Context>(&load);
        TreeIOSaveFactory::add<core::Context>(&save);
    }
}

}

