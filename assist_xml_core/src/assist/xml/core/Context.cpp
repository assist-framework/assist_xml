#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/XmlLoader.h>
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

    //data
    if (c->getDatas().size()) {
        assist::core::helper::TreeElement::SPtr datanode = assist::core::helper::TreeElement::create("DataNode");
        for (auto it=c->getDatas().cbegin();it!=c->getDatas().cend();it++) {
            xml::XMLFactory::save((*it).get(),(*it)->getDataTypeInfo(),datanode);
        }
        root->insertEndChild(datanode);
    }

    //other
    for (auto it=c->getNodes().cbegin();it!=c->getNodes().cend();it++) {
        if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) continue;

        xml::XMLFactory::save((*it).get(),(*it)->getTypeInfo(),root);
    }

    parent->insertEndChild(root);
}




class ConnectionLoading {
public:

   bool isLoaded() { return m_loaded; }

   bool load() {
   //     if (m_loaded) return false;

   //     auto src_node = core::Context::getRootContext()->getNode(m_src_id).lock();
   //     if (src_node == NULL) return false;

   //     auto dst_node = core::Context::getRootContext()->getNode(m_dst_id).lock();
   //     if (dst_node == NULL) return false;

   //     BaseConnectable * src = src_node->getConnectable(m_src_pin,m_src_type);
   //     if (src==NULL) return false;

   //     BaseConnectable * dst = dst_node->getConnectable(m_dst_pin,m_dst_type);
   //     if (dst==NULL) return false;

   //     if (m_src_type==std::string("INPUT") && m_dst_type==std::string("OUTPUT")) {
   //         if (src->canAddInput(dst)) {
   //             src->addInput(dst);
   //             m_loaded = true;
   //             return true;
   //         } else if (dst->canAddOutput(src)) {
   //             dst->addOutput(src);
   //             m_loaded = true;
   //             return true;
   //         }
   //     }

   //     if (m_src_type==std::string("OUTPUT") && m_dst_type==std::string("INPUT")) {
   //         if (src->canAddOutput(dst)) {
   //             src->addOutput(dst);
   //             m_loaded = true;
   //             return true;
   //         } else if (dst->canAddInput(src)) {
   //             dst->addInput(src);
   //             m_loaded = true;
   //             return true;
   //         }
   //     }

   // #ifdef ASSIST_COMPATIBILITY
   //     //For compatibility with old param scenes
   //     if (src->canAddInput(dst) || dst->canAddOutput(src)) {
   //         src->addInput(dst);
   //         dst->addOutput(src);
   //         m_loaded = true;
   //         std::cerr << "You are using caompatibility load of connections save/reload your scene" << std::endl;
   //         std::cerr << *this << std::endl;
   //         return true;
   //     } else if (src->canAddOutput(dst) || dst->canAddInput(src)) {
   //         src->addOutput(dst);
   //         dst->addInput(src);
   //         m_loaded = true;
   //         std::cerr << "You are using caompatibility load of connections save/reload your scene" << std::endl;
   //         std::cerr << *this << std::endl;
   //         return true;
   //     }
   // #endif

       return false;
   }

   //void ConnectionLoading::printError() {
   //    if (m_loaded) return;

   //    auto src_node = core::Context::getRootContext()->getNode(m_src_id).lock();
   //    if (src_node == NULL) std::cerr << "NO SRC NODE" << std::endl;

   //    auto dst_node = core::Context::getRootContext()->getNode(m_dst_id).lock();
   //    if (dst_node == NULL) std::cerr << "NO DST NODE" << std::endl;

   //    BaseConnectable * src = NULL;
   //    BaseConnectable * dst = NULL;

   //    if (src_node) {
   //        src = src_node->getConnectable(m_src_pin,m_src_type);
   //        if (src == NULL) std::cerr << "NO SRC Connectable" << std::endl;
   //    }

   //    if (dst_node) {
   //        dst = dst_node->getConnectable(m_dst_pin,m_dst_type);
   //        if (dst == NULL) std::cerr << "NO DST Connectable" << std::endl;
   //    }

   //    if (src && dst) {
   //        if (! src->canAddInput(dst)) std::cerr << "CANNOT ADDINPUT " << src->getName() << " :: " << dst->getName()  << std::endl;
   //        if (! src->canAddOutput(dst)) std::cerr << "CANONT ADDOUTPUT" << std::endl;
   //    }
   //}

   // static ConnectionLoading::SPtr create(size_t id, core::helper::TreeElement::SPtr e) {
   //     SPtr res(new ConnectionLoading());

   //     res->m_src_id = id;
   //     e->getAttribute("src_pin",res->m_src_pin);
   //     e->getAttribute("src_type",res->m_src_type);

   //     e->getAttribute("dst_id",res->m_dst_id);
   //     e->getAttribute("dst_pin",res->m_dst_pin);
   //     e->getAttribute("dst_type",res->m_dst_type);

   //     return res;
   // }


   // static ConnectionLoading create(core::helper::TreeElement::SPtr e) {
   //     SPtr res(new ConnectionLoading());

   //     e->getAttribute("src_id",res->m_src_id);
   //     e->getAttribute("src_pin",res->m_src_pin);
   //     e->getAttribute("src_type",res->m_src_type);

   //     e->getAttribute("dst_id",res->m_dst_id);
   //     e->getAttribute("dst_pin",res->m_dst_pin);
   //     e->getAttribute("dst_type",res->m_dst_type);

   //     return res;
   // }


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

static void steal_connections(core::BaseNode::SPtr c, core::helper::TreeElement::SPtr rootElement,std::vector<ConnectionLoading> & connections) {
    // std::vector<core::helper::TreeElement::SPtr> toRemove;

    // for (unsigned i=0;i<rootElement->childs().size();i++) {
    //     if (rootElement->childs()[i]->Value() == "Connection") {
    //         toRemove.push_back(rootElement->childs()[i]);
    //     } else {
    //         steal_connections(rootElement->childs()[i],connections);
    //     }
    // }

    // for (unsigned i=0;i<toRemove.size();i++) {
    //     rootElement->removeChild(toRemove[i]);
    //     connections.push_back(ConnectionLoading::create(toRemove[i]));
    // }

    for(auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
        const std::string & value = it->second;
        if (value.empty()) continue;
        if (value[0] == '@') {
            core::BaseConnectable * pin = c->getConnectable(it->first);
            if (pin == NULL) {
                std::cerr << c->getClassName() << " has no pin named " << it->first << std::endl;
                continue;
            }

            connections.push_back(ConnectionLoading(pin,it->second));
        }
    }
}

static void load_connections(core::Context * c, std::vector<ConnectionLoading> & connections) {
    // //load connection untile at least a new one is loaded
    // bool new_connection = true;
    // while (new_connection) {
    //     new_connection = false;
    //     for (unsigned i=0;i<connections.size();i++)
    //         new_connection |= connections[i]->load();
    // }


    // //    std::cout << "NB CONNECTIONS : " << connections.size() << std::endl;
    // for (unsigned i=0;i<connections.size();i++) {
    //     if (! connections[i]->isLoaded()) {
    //         std::cerr << "Cannot load connection :" << *(connections[i].get()) << std::endl;
    //         //            connections[i]->printError();
    //     }
    // }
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
   xml::XMLFactory::load(dataNode.get(),dataNode->getDataTypeInfo(),e);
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
   xml::XMLFactory::load(obj.get(),obj->getTypeInfo(),e);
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

    load_connections(c,connections);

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

