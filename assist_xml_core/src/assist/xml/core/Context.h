#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/xml/ConnectionLoading.h>
#include <assist/xml/core/ContextXMLLoad.h>

namespace assist::xml {

static bool save(core::Context * c, TreeElement::SPtr root) {
//    TreeElement::SPtr root = TreeElement::create("Node");

    std::set<std::string> plugins;
    assist::core::helper::PluginRepository::getLoadedPlugins(plugins);

    //plugins
    for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
        TreeElement::SPtr plugin=TreeElement::create("RequiredPlugin");
        plugin->setAttribute("plugin",it->c_str());
        root->insertEndChild(plugin);
    }

    root->insertEndChild(NewLineTreeElement::create());

    //data
    if (c->getDatas().size()) {
        TreeElement::SPtr datanode = TreeElement::create("DataNode");
        for (auto it=c->getDatas().cbegin();it!=c->getDatas().cend();it++) {
            xml::XMLFactory::save(*it,datanode);
        }
        root->insertEndChild(datanode);
    }

    root->insertEndChild(NewLineTreeElement::create());

    //other
    for (auto it=c->getNodes().cbegin();it!=c->getNodes().cend();it++) {
        if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) continue;

        xml::XMLFactory::save(*it,root);
    }

//    parent->insertEndChild(root);

    return true;
}

static void load_data(core::Context * c, TreeElement::SPtr e) {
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

   xml::XMLFactory::load(dataNode,e);
}

static void load_node(core::Context * c, TreeElement::SPtr e) {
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

   xml::XMLFactory::load(obj,e);
}

static bool load(core::Context * c, TreeElement::SPtr rootElement) {
    //load plugins
    for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
        TreeElement::SPtr e = *it;

       // get the name attribute of student
       if (e->Value() != std::string("RequiredPlugin")) continue;

       if (e->Attribute("plugin")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("plugin"));
       else if (e->Attribute("pluginName")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("pluginName"));
    }

    //Second pass (creation of data)
    for (unsigned i=0;i<rootElement->childs().size();i++) {
        TreeElement::SPtr e = rootElement->childs()[i];

        if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;

        if(std::string(e->Value()) == std::string("DataNode")) {
            for (unsigned j=0;j<e->childs().size();j++) {
                load_data(c,e->childs()[j]);
            }
        }
    }

    //Last pass (creation of every node)
    for (unsigned i=0;i<rootElement->childs().size();i++) {
        TreeElement::SPtr e = rootElement->childs()[i];

        if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;
        if(std::string(e->Value()) == std::string("DataNode")) continue;

        load_node(c,e);
    }

    return true;
}

}

