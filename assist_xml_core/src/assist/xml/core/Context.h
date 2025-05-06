#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/xml/core/ConnectionLoading.h>

namespace assist::xml::Context {

static void save(core::Context * c, core::helper::TreeElement::SPtr parent) {
    assist::core::helper::TreeElement::SPtr root = assist::core::helper::TreeElement::create("Root");

    std::set<std::string> plugins;
    assist::core::helper::PluginRepository::getLoadedPlugins(plugins);

    //plugins
    for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
        core::helper::TreeElement::SPtr plugin=core::helper::TreeElement::create("RequiredPlugin");
        plugin->setAttribute("plugin",it->c_str());
        root->insertEndChild(plugin);
    }

    root->insertEndChild(core::helper::NewLineTreeElement::create());

    //data
    if (c->getDatas().size()) {
        assist::core::helper::TreeElement::SPtr datanode = assist::core::helper::TreeElement::create("DataNode");
        for (auto it=c->getDatas().cbegin();it!=c->getDatas().cend();it++) {
            xml::XMLFactory::save(*it,datanode);
        }
        root->insertEndChild(datanode);
    }

    root->insertEndChild(core::helper::NewLineTreeElement::create());

    //other
    for (auto it=c->getNodes().cbegin();it!=c->getNodes().cend();it++) {
        if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) continue;

        xml::XMLFactory::save(*it,root);
    }

    parent->insertEndChild(root);
}

static void load_data(core::Context * c, core::helper::TreeElement::SPtr e,std::vector<ConnectionLoading> & connections) {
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
   ConnectionLoading::steal_connections(dataNode,e,connections);
   xml::XMLFactory::load(dataNode,e);
}

static void load_node(core::Context * c, core::helper::TreeElement::SPtr e,std::vector<ConnectionLoading> & connections) {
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
   ConnectionLoading::steal_connections(obj,e,connections);
   xml::XMLFactory::load(obj,e);
}

static void load(core::Context * c, core::helper::TreeElement::SPtr rootElement) {
    c->clear();

    //load plugins
    for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
        core::helper::TreeElement::SPtr e = *it;

       // get the name attribute of student
       if (e->Value() != std::string("RequiredPlugin")) continue;

       if (e->Attribute("plugin")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("plugin"));
       else if (e->Attribute("pluginName")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("pluginName"));
    }

    std::vector<ConnectionLoading> connections;

    //Second pass (creation of data)
    for (unsigned i=0;i<rootElement->childs().size();i++) {
        core::helper::TreeElement::SPtr e = rootElement->childs()[i];

        if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;

        if(std::string(e->Value()) == std::string("DataNode")) {
            for (unsigned j=0;j<e->childs().size();j++) {
                load_data(c,e->childs()[j],connections);
            }
        }
    }

    //Last pass (creation of every node)
    for (unsigned i=0;i<rootElement->childs().size();i++) {
        core::helper::TreeElement::SPtr e = rootElement->childs()[i];

        if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;
        if(std::string(e->Value()) == std::string("DataNode")) continue;

        load_node(c,e,connections);
    }

    ConnectionLoading::load_connections(connections);

    //Last pass to initialize the datas
    // initializeDataFromXML(rootElement);

    c->initContext();
}

}

