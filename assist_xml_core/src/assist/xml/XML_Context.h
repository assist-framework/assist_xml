#pragma once

#include <assist/core/model/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/model/nodes/BlockNode.h>

namespace assist::xml {


namespace XML_Context {

    static bool save(core::Context * c, TreeElement * root) {
    //    TreeElement * root = TreeElement::create("Node");

        std::set<std::string> plugins;
        assist::core::helper::PluginRepository::getLoadedPlugins(plugins);

        //plugins
        for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
            if ((*it) == "assist_xml") continue;

            TreeElement * plugin=root->addChild("RequiredPlugin");
            plugin->bind(assist::core::helper::PluginRepository::getHandle(*it));
            plugin->addAttribute("plugin",it->c_str())->bind(c);
        }


        //data
        if (c->getDatas().cbegin() != c->getDatas().cend()) {
            TreeElement * datanode = root->addChild("DataNode");
            for (auto d : c->getDatas()) {
                TreeElement * child = datanode->addChild(d->getClassName());
                xml::XMLSaveFactory::invoke(d,child);
            }
            datanode->bind(c);
        }

        //other
        for (auto n : c->getNodes()) {
            if (dynamic_cast<core::BaseDataNode*>(n)) continue;

            TreeElement * child = root->addChild(n->getClassName());
            xml::XMLSaveFactory::invoke(n,child);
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

       xml::XMLLoadFactory::invoke(dataNode,e);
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

       xml::XMLLoadFactory::invoke(obj,e);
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
        XMLLoadFactory::add<core::Context>(&load);
        XMLSaveFactory::add<core::Context>(&save);
    ;

    }
}

}

