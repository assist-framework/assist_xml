#pragma once

#include <assist/core/Context.h>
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
            plugin->addAttribute("plugin",it->c_str());
        }

        root->addNewLine();

        //data
        if (c->getDatas().size()) {
            TreeElement * datanode = root->addChild("DataNode");
            for (auto it=c->getDatas().cbegin();it!=c->getDatas().cend();it++) {
                xml::XMLSaveFactory::invoke(*it,datanode);
            }
        }

        root->addNewLine();

        //other
        for (auto it=c->getNodes().cbegin();it!=c->getNodes().cend();it++) {
            if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) continue;

            TreeElement * child = root->addChild((*it)->getClassName());
            if (xml::XMLSaveFactory::invoke(*it,child)) {
                child->bind((*it).get());
            }
        }

    //    parent->insertEndChild(root);

        return true;
    }

    static void load_data(core::Context * c, TreeElement * e) {
       assist::core::BaseObjectDescription arg;

       arg.className = e->Value();
       e->getAttribute("template",arg.templateName);
       e->getAttribute("namespace",arg.namespaceName);

       core::BaseDataNode::SPtr dataNode = std::dynamic_pointer_cast<core::BaseDataNode>(core::ObjectFactory::create(&arg));
       if (! dataNode) {
           std::cerr << "Error cannot create Data with type " << arg.className << std::endl;
           return ;
       }

       c->addNode(dataNode);

       if (xml::XMLLoadFactory::invoke(dataNode,e)) {
           e->bind(dataNode.get());
       }
    }

    static void load_node(core::Context * c, TreeElement * e) {
       assist::core::BaseObjectDescription arg;

       arg.className = e->Value();
       e->getAttribute("template",arg.templateName );
       e->getAttribute("namespace",arg.namespaceName);

       core::BaseNode::SPtr obj = core::ObjectFactory::create(&arg);

       if (obj == NULL) {
           std::cerr << "Error cannot create Task with type " << arg.className << std::endl;
           return;
       }

       c->addNode(obj);

       if (xml::XMLLoadFactory::invoke(obj,e)) {
           e->bind(obj.get());
       }
    }

    static bool load(core::Context * c, TreeElement * rootElement) {
        rootElement->bind(c);

        //load plugins
        for (auto e : rootElement->childs()) {
           // get the name attribute of student
           if (e->Value() != std::string("RequiredPlugin")) continue;

           if (auto attr = e->Attribute("plugin")) {
               assist::core::helper::PluginRepository::load_plugin(attr->get());
               attr->bind(c);
           } else if (auto attr = e->Attribute("pluginName")) {
               assist::core::helper::PluginRepository::load_plugin(attr->get());
               attr->bind(c);
           }

           e->bind(c);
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
            load_node(c,e);
        }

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

