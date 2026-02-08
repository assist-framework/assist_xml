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
            TreeElement * plugin=root->createChild("RequiredPlugin");
            plugin->setAttribute("plugin",it->c_str());
        }

        root->addNewline("\n");

        //data
        if (c->getDatas().size()) {
            TreeElement * datanode = root->createChild("DataNode");
            for (auto it=c->getDatas().cbegin();it!=c->getDatas().cend();it++) {
                xml::XMLSaveFactory::invoke(*it,datanode);
            }
        }

        root->addNewline("\n");

        //other
        for (auto it=c->getNodes().cbegin();it!=c->getNodes().cend();it++) {
            if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) continue;

            TreeElement * child = root->createChild((*it)->getClassName());
            xml::XMLSaveFactory::invoke(*it,child);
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

       xml::XMLLoadFactory::invoke(dataNode,e);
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

       xml::XMLLoadFactory::invoke(obj,e);
    }

    static bool load(core::Context * c, TreeElement * rootElement) {
        //load plugins
        for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
            TreeElement * e = (*it);

           // get the name attribute of student
           if (e->Value() != std::string("RequiredPlugin")) continue;

           if (e->Attribute("plugin")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("plugin")->get());
           else if (e->Attribute("pluginName")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("pluginName")->get());
        }

        //Second pass (creation of data)
        for (unsigned i=0;i<rootElement->childs().size();i++) {
            TreeElement * e = rootElement->childs()[i];

            if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;

            if(std::string(e->Value()) == std::string("DataNode")) {
                for (unsigned j=0;j<e->childs().size();j++) {
                    load_data(c,e->childs()[j]);
                }
            }
        }

        //Last pass (creation of every node)
        for (unsigned i=0;i<rootElement->childs().size();i++) {
            TreeElement * e = rootElement->childs()[i];

            if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;
            if(std::string(e->Value()) == std::string("DataNode")) continue;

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

