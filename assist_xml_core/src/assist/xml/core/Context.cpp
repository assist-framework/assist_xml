#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>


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

class ConnectionLoading {
public:

   bool isLoaded() { return m_loaded; }

   bool load() {
        if (m_loaded) return false;

        auto n = m_link.find('.');
        if (n==m_link.npos) {
            std::string name_dst = m_link.substr(1);
            auto dst_node = core::Context::getRootContext()->getData(name_dst).lock();
            if (dst_node == NULL) return false;

            if (m_pin->canAddInput(dst_node.get())) {
                m_pin->addInput(dst_node.get());
                m_loaded = true;
            }

            if (m_pin->canAddOutput(dst_node.get())) {
                m_pin->addOutput(dst_node.get());
                m_loaded = true;
            }
        } else {
            std::string name_node_dst = m_link.substr(1,n);
            std::string name_pin_dst = m_link.substr(n+1);

            auto dst_node = core::Context::getRootContext()->getNode(name_node_dst).lock();
            if (dst_node == NULL) return false;

            auto c = dst_node->getConnectable(name_pin_dst);
            if (c==NULL) return false;

            if (m_pin->canAddInput(c)) {
                m_pin->addInput(c);
                m_loaded = true;
            }

            if (m_pin->canAddOutput(c)) {
                m_pin->addOutput(c);
                m_loaded = true;
            }
        }

       return m_loaded;
   }

   friend inline std::ostream& operator << ( std::ostream& out, const ConnectionLoading & c) {
       return out << " src_pin:" << c.m_pin->getName()
                  << " dst_pin:" << c.m_link;
   }

   ConnectionLoading(core::BaseConnectable * pin, const std::string & link)
    : m_pin(pin)
    , m_link(link)
    , m_loaded(false)
   {}

private:
   core::BaseConnectable * m_pin;
   std::string m_link;
   bool m_loaded;
};

static void steal_connections(core::BaseNode::SPtr node, core::helper::TreeElement::SPtr rootElement,std::vector<ConnectionLoading> & connections) {
    std::vector<std::string> toDelete;
    for (auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
        const std::string & value = it->second;
        if (value[0] == '@') {
            core::BaseConnectable * pin = node->getConnectable(it->first);

            if (pin == NULL) {
                std::cerr << "Node " << node->getName() << " (" << node->getClassName() << ") has no attribute "  << it->first << std::endl;
            } else {
                connections.push_back(ConnectionLoading(pin,value));
            }

            toDelete.push_back(it->first);
        }
    }

    for (unsigned i=0;i<toDelete.size();i++) {
        rootElement->delAttribute(toDelete[i]);
    }
}

static void load_connections(std::vector<ConnectionLoading> & connections) {
    // //load connection untile at least a new one is loaded
    bool new_connection = true;
    while (new_connection) {
        new_connection = false;
        for (unsigned i=0;i<connections.size();i++)
            new_connection |= connections[i].load();
    }


    //    std::cout << "NB CONNECTIONS : " << connections.size() << std::endl;
    for (unsigned i=0;i<connections.size();i++) {
        if (! connections[i].isLoaded()) {
            std::cerr << "Cannot load connection :" << connections[i] << std::endl;
            //            connections[i]->printError();
        }
    }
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
   steal_connections(dataNode,e,connections);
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
   steal_connections(obj,e,connections);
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

    load_connections(connections);

    //Last pass to initialize the datas
    // initializeDataFromXML(rootElement);

    c->initContext();
}


//bool loadView(const std::string & filename) {
//    helper::TreeElement::SPtr rootElement;
//    if (! core::helper::XmlLoader::load_document(rootElement,filename)) {
//        std::cout << "cannot parse view filename = " << filename << std::endl;
//        return false;
//    }

//#ifdef ASSIST_COMPATIBILITY

//    core::helper::TreeElement::SPtr backend = NULL;
//    for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
//        core::helper::TreeElement::SPtr e = *it;

//        if (e->Value() == "Menu") {
//            e->setValue("MenuBar");
//        } else if (e->Value() == "Context") {
//            e->setValue("NodeEditor");
//        } else if (e->Value() == "GlfwBackend") {
//            backend = helper::TreeElement::create("Backend");
//            backend->insertEndChild(e);
//        }
//    }
//    if (backend) {
//        rootElement->removeChild(backend->childs()[0]);
//        rootElement->insertEndChild(backend);
//    }

//#endif

//    core::Context::getRootContext()->internalData().loadFromXml(rootElement);

//    return true;
//}


//bool Context::doLoadXML(const std::string & filename) {
//    helper::TreeElement::SPtr rootElement;

//    if (! helper::XmlLoader::load_document(rootElement,filename)) {
//        std::cout << "cannot parse xml filename = " << filename << std::endl;
//        return false;
//    }

//    assist::core::helper::FileRepository::setScenePath(filename);

//    clear();
////    ctx->internalData().clear();

//    //load plugins
//    for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
//        helper::TreeElement::SPtr e = *it;

//        // get the name attribute of student
//        if (e->Value() != std::string("RequiredPlugin")) continue;

//        if (e->Attribute("plugin")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("plugin"));
//        else if (e->Attribute("pluginName")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("pluginName"));
//    }

//    //Recursive for every context
//    createNodesFromXML(rootElement);

//    //Last pass to initialize the datas
////    initializeDataFromXML(rootElement);

//    initContext(this);

//    std::string viewfile;
//    if(core::helper::FileRepository::getParentDirectory(filename) == "") //if empty, no / at start
//    {
//        viewfile = "." + core::helper::FileRepository::fileName(filename) + std::string(".view");
//    }
//    else
//    {
//        viewfile = core::helper::FileRepository::getParentDirectory(filename) + "/." +
//                               core::helper::FileRepository::fileName(filename) + std::string(".view");
//    }

//    if(loadView(viewfile)
//#ifdef ASSIST_COMPATIBILITY
//            || loadView(filename + std::string(".view"))
//#endif
//       )
//    {
//        std::cout << " -> View file loaded !" << std::endl;
//    }

//    return true;
//}




////void Context::initializeDataFromXML(helper::TreeElement::SPtr rootElement) {
////    for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
////        helper::TreeElement::SPtr e = *it;

////        if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;
////        if (std::string(e->Value()) == std::string("ContextNode"))
////        {
////            initializeDataFromXML(e); //Keep the root context to make global research
////        }
////        if (std::string(e->Value()) == std::string("DataNode")) //If it is a DataNode
////        {
////            BaseDataNode::SPtr dataNode = NULL;/*ctx->getGlobalTask(id);*/
//////            if (e->Attribute("id"))
//////            {
//////                size_t id;
//////                std::stringstream ss(e->Attribute("id"));
//////                ss >> id;
//////                dataNode = getData(id).lock();
//////            }
//////            else
//////            {
////                dataNode = getData(std::string(e->Attribute("name"))).lock();
////            }
////            if (dataNode == NULL) continue;

////            if(/*!(dataNode->hasWriter()) && e->Attribute("value") &&*/ e->Attribute("value"))
////                dataNode->setValueString(e->Attribute("value"));
////        }
////    }
////}

//bool Context::doSaveXML(const std::string & filename) {

//    std::cout <<"Saving xml in : "<<filename<<" ..."<<std::endl;

//    helper::TreeElement::SPtr node=helper::TreeElement::create("Node");

//    //plugins
//    std::set<std::string> plugins;
//    assist::core::helper::PluginRepository::getLoadedPlugins(plugins);

//    for (auto it=plugins.cbegin();it!=plugins.cend();it++)
//    {
//        helper::TreeElement::SPtr plugin=helper::TreeElement::create("RequiredPlugin");
//        plugin->setAttribute("plugin",it->c_str());
//        node->insertEndChild(plugin);
//    }

//    //recursive
////    saveContextToXML(node);
//    for (auto it=m_nodes.cbegin();it!=m_nodes.cend();it++) {
//        (*it)->save_object(node);
//    }

//    if (! helper::XmlLoader::save_document(node,filename))
//    {
//        std::cout << "WARNING : Failed to save xml file ! "<<std::endl;
//        return false;
//    }


//    std::cout << "Xml saving complete ! "<<std::endl;
//    assist::core::helper::FileRepository::setScenePath(filename);




//    std::string viewfile = core::helper::FileRepository::getParentDirectory(filename) + "/." +
//                           core::helper::FileRepository::fileName(filename) + std::string(".view");

//    std::cout << "Saving view in : " << viewfile << " ... " << std::endl;

//    core::helper::TreeElement::SPtr node_view = core::helper::TreeElement::create("Node");

//    core::Context::getRootContext()->internalData().saveToXml(node_view);

//    if (! core::helper::XmlLoader::save_document(node_view,viewfile))
//    {
//        std::cout << "WARNING : Failed to save view file ! "<<std::endl;
//        return false;
//    }

//    std::cout << "View saving complete ! "<<std::endl;

//    return true;
//}


int res = XMLFactory::add<core::Context>(&save,&load);

}

