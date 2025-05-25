#pragma once

#include <string>
#include <vector>
#include <functional>
#include <assist/xml/XmlLoader.h>
#include <assist/xml/ConnectionLoading.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/NodeEditor.h>

namespace assist::xml {

class InternalNode {
public :
    typedef std::shared_ptr<InternalNode> SPtr;

    virtual core::BaseConnectable * getConnectable(const std::string & s) = 0;

    virtual std::string getClassName() = 0;

};

class AssistInternalNode : public InternalNode {
public :
    typedef std::shared_ptr<AssistInternalNode> SPtr;

    AssistInternalNode(core::BaseNode::WPtr n)
    : m_node(n) {}

    core::BaseConnectable * getConnectable(const std::string & s) override {
        auto n = m_node.lock();
        return n->getConnectable(s);
    }

    std::string getClassName() override {
        auto n = m_node.lock();
        return n->getClassName();
    }

private:
    core::BaseNode::WPtr m_node;
};

class SofaObjectInternalNode : public InternalNode {
public :
    typedef std::shared_ptr<SofaObjectInternalNode> SPtr;

    SofaObjectInternalNode(sofa::core::objectmodel::BaseObject* n)
    : m_node(n) {}

    core::BaseConnectable * getConnectable(const std::string & name) override {
        auto assist = sofaplugin::toAssist(m_node);
        for (auto it = assist->getConnectableIterator();!it->end();it->next()) {
            core::BaseConnectable * pin = it->get();
            if (pin->getName() == name) return pin;
        }

        auto it_data = m_node->getDataAliases().find(name);
        if (it_data == m_node->getDataAliases().cend()) return NULL;

        return sofaplugin::toAssist(it_data->second).get();
    }

    std::string getClassName() override { return m_node->getClassName() + "[" + m_node->getPathName() + "]"; }

private:
    sofa::core::objectmodel::BaseObject* m_node;
};

class SofaNodeInternalNode : public InternalNode {
public :
    typedef std::shared_ptr<SofaNodeInternalNode> SPtr;

    SofaNodeInternalNode(sofa::simulation::Node * n)
    : m_node(n) {}

    core::BaseConnectable * getConnectable(const std::string & s) override {
//        auto assist = sofaplugin::BaseAssistSofaObject::toAssist(m_node);
//        for (auto it = assist->getConnectableIterator();!it->end();it->next()) {
//            core::BaseConnectable * pin = it->get();
//            if (pin->getName() == name) return pin;
//        }

//        auto it_data = m_node->getDataAliases().find(s);
//        if (it_data == m_node->getDataAliases().cend()) return NULL;

//        return assist->export_wrapper(it_data->second).get();
        return NULL;
    }

    std::string getClassName() override { return m_node->getClassName(); }

private:
    sofa::simulation::Node * m_node;
};



class OldConnection : public BaseConnectionLoading {
public:

    typedef std::shared_ptr<OldConnection> SPtr;

    OldConnection(TreeElement::SPtr c, std::map<size_t,InternalNode::SPtr> & m)
    : m_connection(c)
    , m_map(m) {}

    bool load() {
        size_t dst_id;
        size_t src_id;

        m_connection->getAttribute("dst_id",dst_id);
        m_connection->getAttribute("src_id",src_id);

        std::string dst_pin(m_connection->Attribute("dst_pin"));
        std::string src_pin(m_connection->Attribute("src_pin"));
        std::string src_type(m_connection->Attribute("src_type"));

        auto it_src = m_map.find(src_id);
        if (it_src == m_map.cend()) {
            m_error = " no source node with id " + src_id;
            return false;
        }

        auto it_dst = m_map.find(dst_id);
        if (it_dst == m_map.cend()) {
            m_error = " no dest node with id " + dst_id;
            return false;
        }

        core::BaseConnectable * c_src = it_src->second->getConnectable(src_pin);
        if (c_src==NULL) {
            m_error = " no src pin " + src_pin + " in class " + it_src->second->getClassName() ;
            return false;
        }

        core::BaseConnectable * c_dst = it_dst->second->getConnectable(dst_pin);
        if (c_dst==NULL) {
            m_error = " no src pin " + dst_pin + " in class " + it_dst->second->getClassName() ;
            return false;
        }

        bool loaded = false;
        m_error = " cannot connect " + it_src->second->getClassName() + "." + c_src->getName() + "(" + core::helper::NameDecoder::decodeClassName(typeid(*c_src)) + ") to " +
                                       it_dst->second->getClassName() + "." + c_dst->getName() + "(" + core::helper::NameDecoder::decodeClassName(typeid(*c_dst)) + ")";

        if (src_type=="INPUT") {
            if (c_src->canAddInput(c_dst)) {
                c_src->addInput(c_dst);
                loaded = true;
            }
            if (c_dst->canAddOutput(c_src)) {
                c_dst->addOutput(c_src);
                loaded = true;
            }
        } else {
            if (c_dst->canAddInput(c_src)) {
                c_dst->addInput(c_src);
                loaded = true;
            }
            if (c_src->canAddOutput(c_dst)) {
                c_src->addOutput(c_dst);
                loaded = true;
            }
        }

        return loaded;
    }

    std::string toString() {
        std::string res = m_error;
        res += " : dst_id=" + std::string(m_connection->Attribute("dst_id")) + " ";
        res += "dst_pin=" + std::string(m_connection->Attribute("dst_pin")) + " ";
        res += "src_id=" + std::string(m_connection->Attribute("src_id")) + " ";
        res += "src_pin=" + std::string(m_connection->Attribute("src_pin")) + " ";
        res += "src_type=" + std::string(m_connection->Attribute("src_type")) + " ";

        return res;
    }


private:
    TreeElement::SPtr m_connection;
    std::map<size_t,InternalNode::SPtr> & m_map;
    std::string m_error;
};



class XMLCompatibility {
public:
    typedef std::shared_ptr<XMLCompatibility> SPtr;


    void load_data(TreeElement::SPtr e) {
       assist::core::BaseObjectDescription arg;

       e->getAttribute("classname",arg.className);
       e->getAttribute("template",arg.templateName);
       e->getAttribute("namespace",arg.namespaceName);
       e->delAttribute("classname");

       size_t id;
       e->getAttribute("id",id);
       e->delAttribute("id");

       core::BaseDataNode::SPtr dataNode = std::dynamic_pointer_cast<core::BaseDataNode>(core::ObjectFactory::create(&arg));
       if (! dataNode) {
           std::cerr << "Error cannot create Data with type " << arg.className << std::endl;
           return ;
       }

       core::Context::getRootContext()->addNode(dataNode);
       size_t load_id = id;
       m_map_id[load_id] = AssistInternalNode::SPtr(new AssistInternalNode(dataNode));

       xml::XMLFactory::load(dataNode,e);
    }

    void load_node(TreeElement::SPtr e) {
       assist::core::BaseObjectDescription arg;

       arg.className = e->Value();
       e->getAttribute("template",arg.templateName );
       e->getAttribute("namespace",arg.namespaceName);

       size_t id;
       e->getAttribute("id",id);
       e->delAttribute("id");

       core::BaseNode::SPtr obj = core::ObjectFactory::create(&arg);
       if (obj == NULL) {
           std::cerr << "Error cannot create Task with type " << arg.className << std::endl;
           return;
       }
       size_t load_id = id;
       m_map_id[load_id] = AssistInternalNode::SPtr(new AssistInternalNode(obj));

       core::Context::getRootContext()->addNode(obj);

       for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
            auto c = *it;
            if (c->Value() == "Connection") {
                OldConnection::SPtr l(new OldConnection(c,m_map_id));
                ConnectionLoading::add(l);
            }
       }

       xml::XMLFactory::load(obj,e);
    }

    //Affect a default name to component if it's not in the XML
    //Warning : not shur it's exactly the SOFA algo
    //For instance if you have several components in the same node, some with names other not, it's not guarentee it will work
    void parse_sofa_name(std::map<std::string,unsigned> & map, TreeElement::SPtr e) {
        if (e->Value() == "Node") {
            std::map<std::string,unsigned> tmp_name;
            for (auto it = e->childs().cbegin();it!=e->childs().cend();it++)    {
                parse_sofa_name(tmp_name,*it);
            }
        } else {
            if (e->Attribute("name")) return;

            map[e->Value()]++;
            unsigned id = map[e->Value()];
            e->setAttribute("name",e->Value() + std::to_string(id));

        }
    }

    void load_sofa_scene(sofaplugin::SofaRoot::SPtr sofa, const std::string & filename) {
//        if (d_filename.getValue().empty()) return;

        std::string scene = assist::core::helper::FileRepository::getFullPath(filename);
        if (scene.empty()) {
           std::cout << "Cannot load scene " << filename << scene << std::endl;
           return;
        }

//        if (filename == scene) return; //already initialized

//load with sofa
#if 0
        sofa::simulation::Node::SPtr root = sofa::simulation::node::load(scene);
        if (root == NULL)
        {
           std::cout << "Error loadling sofa file : " << scene << std::endl;
           return;
        }
        while (root->object.size()) sofa->getSofaObject()->moveObject(root->object[0]);
        while (root->child.size()) { sofa->getSofaObject()->moveChild(root->child[0]); }
#else
        // sofa::helper::system::TemporaryLocale locale(LC_NUMERIC, "C");

        auto sofa_scn = xml::XmlLoader::load_document(scene);
        if (sofa_scn) {
            //force name of component!
            //This is necessary since the sofa factory allocate automatically names to components but in our loader it's not the case
            //The bname are used to compute ids, so it'sz very important to make shure components have names in the XML to load them properly
            std::map<std::string,unsigned> tmp_name;
            for (auto it = sofa_scn->childs().cbegin();it!=sofa_scn->childs().cend();it++) {
               parse_sofa_name(tmp_name,*it);
            }

            // auto parent = assist::core::helper::FileRepository::getParentDirectory(scene);
            if (!scene.empty()) {
                auto parent = assist::core::helper::FileRepository::getParentDirectory(assist::core::helper::FileRepository::getRelativePathFromScene(scene));
                sofa->d_sofa_path.beginEdit() = parent;
                sofa->d_sofa_path.endEdit();
            }

//            sofa::helper::system::SetDirectory chdir ( scene );
//            sofa->d_sofa_path.setValue(scene);
            xml::XMLFactory::load(sofa.get(),typeid(sofaplugin::SofaRoot),sofa_scn);
        }
#endif
    }

    void set_sofa_id(size_t id,sofa::simulation::Node * node) {
//        std::size_t id = std::hash<std::string>{}(getSofaObject()->getName());
        for (auto it=node->object.begin();it!=node->object.end();it++) {
            size_t hash_id = id + std::hash<std::string>{}((*it)->getName());

            m_map_id[hash_id] = SofaObjectInternalNode::SPtr(new SofaObjectInternalNode((*it).get()));
        }


        for (auto it=node->child.begin();it!=node->child.end();it++) {
            size_t hash_id = id + std::hash<std::string>{}((*it)->getName());

            m_map_id[hash_id] = SofaNodeInternalNode::SPtr(new SofaNodeInternalNode((*it).get()));
            set_sofa_id(hash_id,(*it).get());
        }
    }

    void load_sofa_connection(TreeElement::SPtr e) {
        for (unsigned i=0;i<e->childs().size();i++) {
            if(e->childs()[i]->Value() != "Connection") {
                std::cerr << "Cannot read internal connection with value " << e->childs()[i]->Value() << std::endl;
                continue;
            }

            OldConnection::SPtr l(new OldConnection(e->childs()[i],m_map_id));
            ConnectionLoading::add(l);
        }
    }

    void load_sofa(TreeElement::SPtr e) {
       assist::core::BaseObjectDescription arg;

       arg.className = e->Value();
       std::string filename;
       e->getAttribute("filename",filename);
       e->delAttribute("filename");

       size_t id;
       e->getAttribute("id",id);
       e->delAttribute("id");

       sofaplugin::SofaRoot::SPtr obj = std::dynamic_pointer_cast<sofaplugin::SofaRoot>(core::ObjectFactory::create(&arg));
       if (obj == NULL) {
           std::cerr << "Error cannot create Task with type " << arg.className << std::endl;
           return;
       }

       for (auto it=e->attributes().cbegin();it!=e->attributes().cend();it++) {
           if (it->first == "filename") continue;
           if (it->first == "id") continue;

           if (auto p = obj->getParam(it->first).lock()) {
               xml::XMLFactory::load(p,e);
           } else {
               std::cerr << "SofaRoot has no attribute " << it->first << ". cannot load attribute in node " << obj->getName() << std::endl;
           }
       }

       core::Context::getRootContext()->addNode(obj);
       if (!filename.empty()) {
           //           sofa::helper::system::DataRepository.addLastPath(assist::core::helper::FileRepository::getScenePath());
           load_sofa_scene(obj,filename);
       }

       //Compatibility to set ids of previous format
       m_map_id[id] = AssistInternalNode::SPtr(new AssistInternalNode(obj));
       set_sofa_id(id,obj->getSofaObject());

       for (unsigned i=0;i<e->childs().size();i++) {
           load_sofa_connection(e->childs()[i]);
       }
    }


    void load_model(TreeElement::SPtr rootElement) {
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
                load_data(e);
            }
        }

        //Last pass (creation of every node)
        for (unsigned i=0;i<rootElement->childs().size();i++) {
            TreeElement::SPtr e = rootElement->childs()[i];

            if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;
            if(std::string(e->Value()) == std::string("DataNode")) continue;

            if(std::string(e->Value()) == std::string("SofaRoot")) load_sofa(e);
            else load_node(e);
        }

        ConnectionLoading::load_connections();

        core::Context::getRootContext()->initContext();
    }


    void loadNode(TreeElement::SPtr c) {
        if (! c->Attribute("name")) {
            std::cerr << "Cannot load " << c->Value() << " without name" << std::endl;
            return;
        }

        auto node = assist::core::Context::getRootContext()->getNode(c->Attribute("name")).lock();
        if (node == NULL) {
            std::cerr << "Cannot find node with name " << c->Attribute("name") << std::endl;
            return;
        }

        auto gui = visual::NodeEditor::toGui(node);
        // node->internalData().get<visual::BaseNodeGui>();

        //if the node-component is not yet created, we save the XML data
        //Indeed we don't know yet which class to create since we don't have any Factory to create the type
        //As soon as the component is created we load the data from the callback
        if (gui == NULL) {
            std::cerr << "CANNOT CREATE GUI fopr node " << node->getName() << std::endl;
            return;
        }
        // node->internalData().addNotifyer(XmlLoadingNodeGuiCallback::create(c));
        // else
        xml::XMLFactory::load(gui,c);
    }

    TreeElement::SPtr convert_node_ed(TreeElement::SPtr loaded) {
        auto res = TreeElement::create("NodeEditor");
        for (auto it=loaded->childs().cbegin();it!=loaded->childs().cend();it++) {
            auto e = *it;

            size_t id;
            e->getAttribute("id",id);
            auto obj_it = m_map_id.find(id);
            if (obj_it == m_map_id.cend()) {
                std::cerr << "Missing object in view file " << e->Value() << std::endl;
                continue;
            }

            //sofa has no cuistomegui anymore
            if (dynamic_pointer_cast<SofaObjectInternalNode>(obj_it->second) ||
                dynamic_pointer_cast<SofaNodeInternalNode>(obj_it->second)) continue;

            auto intenral = TreeElement::create("Node");
            for (auto a=e->attributes().cbegin();a!=e->attributes().cend();a++) {
                if (a->first == "id") continue;
                if (a->first == "template") continue;
                if (a->first == "className") continue;
                intenral->setAttribute(a->first,a->second);
            }
            // res->insertEndChild(intenral);
            loadNode(intenral);
        }
        return res;
    }

    TreeElement::SPtr convert_customgui(TreeElement::SPtr loaded) {
        auto res = TreeElement::create("CustomGui");
        for (auto it=loaded->childs().cbegin();it!=loaded->childs().cend();it++) {
            if ((*it)->Value() == "GLRenderingFrame") {
                (*it)->setValue("OpenGlViewer");
            }
            (*it)->delAttribute("id");

            res->insertEndChild(*it);
        }
        return res;
    }

    TreeElement::SPtr convert_view(TreeElement::SPtr loaded) {
        auto res = TreeElement::create("Node");

        for (auto it=loaded->childs().cbegin();it!=loaded->childs().cend();it++) {
            auto e = *it;

            if (e->Value() == "Backend") {
                res->insertEndChild(e);
            } else if (e->Value() == "CustomGui") {
                res->insertEndChild(convert_customgui(e));
            } else if (e->Value() == "NodeEditor") {
                res->insertEndChild(convert_node_ed(e));
            }
        }

        return res;
    }

private:
    std::map<size_t,InternalNode::SPtr> m_map_id;
};




}
