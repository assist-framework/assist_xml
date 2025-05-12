#pragma once

#include <string>
#include <vector>
#include <functional>
#include <assist/xml/XmlLoader.h>
#include <assist/xml/ConnectionLoading.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/core/helper/NameDecoder.h>

namespace assist::xml {

//class Nogroup_Compatibility : public XMLCompatibility
//{
//public:
//    typedef std::shared_ptr<Nogroup_Compatibility> SPtr;

//    // core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded) override {

//    //     //write:
//    //     //auto res = core::helper::TreeElement::create("DataNode"); // create a tree
//    //     //auto rt = core::helper::TreeElement::create(loaded->Value()); // create a tree
//    //     //rt->addAttribute("dst_type","OUTPUT")

//    //     //auto c = core::helper::TreeElement::create(...)
//    //     //rt->insertEndChild(c);

//    //     //read
//    //     //loaded->Value() // get name of tree elem
//    //     //loaded->attributes()  ==> map<string,string>
//    //     //loaded->childs() ==> vector<core::helper::TreeElement::SPtr>
//    //     for (unsigned i=0;i<loaded->childs().size();i++) {
//    //         std::cout << loaded->childs()[i]->Value() << std::endl;
//    //     }
//    //     return loaded;
//    // }

//    static void dumpTree(const core::helper::TreeElement::SPtr &e, std::ostream &os, int indent = 0)
//    {
//        std::string i(indent, ' ');
//        os << i << "<" << e->Value();
//        for (auto &kv : e->attributes())
//            os << " " << kv.first << "=\"" << kv.second << "\"";
//        auto &kids = e->childs();
//        if (kids.empty())
//        {
//            os << " />\n";
//        }
//        else
//        {
//            os << ">\n";
//            for (auto &c : kids)
//                dumpTree(c, os, indent + 2);
//            os << i << "</" << e->Value() << ">\n";
//        }
//    }

//    core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded)
//    {
//        using TE = core::helper::TreeElement;
//        using SPtr = TE::SPtr;
//        using Map = std::unordered_map<std::string, std::string>;

//        Map idToName;
//        for (auto &c : loaded->childs())
//        {
//            // if (c->Value() == "DataNode")
//            // {
//                auto id = c->attributes().at("id");
//                auto name = c->attributes().at("name");
//                idToName[id] = name;
//            // }
//        }

//        auto root = TE::create("Root");

//        for (auto &c : loaded->childs())
//        {
//            if (c->Value() == "RequiredPlugin")
//            {
//                auto plugin = TE::create("RequiredPlugin");
//                plugin->addAttribute("plugin",
//                                     c->attributes().at("plugin"));
//                root->insertEndChild(plugin);
//            }
//        }

//        {
//            auto dataRoot = TE::create("DataNode");
//            for (auto &c : loaded->childs())
//            {
//                if (c->Value() == "DataNode")
//                {
//                    auto cls = c->attributes().at("classname"); // i will replace it with "bool"
//                    auto name = c->attributes().at("name");
//                    auto leaf = TE::create(cls);
//                    leaf->addAttribute("name", name);
//                    for (auto &kv : c->attributes()) {
//                        if (kv.first != "classname" && kv.first != "name" && kv.first != "id") {
//                            leaf->addAttribute(kv.first, kv.second);
//                        }
//                    }

//                    dataRoot->insertEndChild(leaf);
//                }
//            }
//            root->insertEndChild(dataRoot);
//        }

//        for (auto &c : loaded->childs())
//        {

//            auto name = c->attributes().at("name");
//            auto ns = c->attributes().at("namespace");
//            std::string out;
//            std::string in;
//            for (auto &cc : c->childs())
//                if (cc->Value() == "Connection"){
//                    in = "@" + idToName[cc->attributes().at("src_id")];
//                    out = "@" + idToName[cc->attributes().at("dst_id")];}

//            auto ne = TE::create(c->Value());
//            ne->addAttribute("name", name);
//            if (in != "@")
//                ne->addAttribute("input", in);
//            if (out != "@")
//                ne->addAttribute("output", out);

//            for (auto &kv : c->attributes()) {
//                if (kv.first != "src_id" && kv.first != "name" && kv.first != "id" && kv.first != "dst_id") {
//                    ne->addAttribute(kv.first, kv.second);
//                }
//            }

//            root->insertEndChild(ne);

//        }

//        {
//            // process top‐level Connection elements: assign input/output to the referenced nodes
//            for (auto &c : loaded->childs()) {
//                if (c->Value() == "Connection") {
//                    auto srcId  = c->attributes().at("src_id");
//                    auto dstId  = c->attributes().at("dst_id");
//                    auto srcName = idToName[srcId];
//                    auto dstName = idToName[dstId];
//                    for (auto &node : root->childs()) {
//                        auto it = node->attributes().find("name");
//                        if (it == node->attributes().end())
//                            continue;
//                        if (it->second == srcName)
//                            node->addAttribute("output", "@" + dstName);
//                        if (it->second == dstName)
//                            node->addAttribute("input", "@" + srcName);
//                    }
//                }
//            }
//        }



//        // dumpTree(root, std::cout);
//        return root;
//    }

//    core::helper::TreeElement::SPtr convert_view(core::helper::TreeElement::SPtr loaded)
//    {
//        using TE = core::helper::TreeElement;
//        using SPtr = TE::SPtr;

//        auto root = TE::create("Root");

//        {
//            auto backend = TE::create("Backend");
//            for (auto &c : loaded->childs())
//                if (c->Value() == "Backend")
//                    for (auto &gb : c->childs())
//                        if (gb->Value() == "GlfwBackend")
//                        {
//                            auto ngb = TE::create("GlfwBackend");
//                            for (auto &ew : gb->childs())
//                                if (ew->Value() == "ExternalWindow")
//                                {
//                                    auto w = TE::create("Window");
//                                    for (auto &kv : ew->attributes())
//                                        w->addAttribute(kv.first, kv.second);
//                                    ngb->insertEndChild(w);
//                                }
//                            backend->insertEndChild(ngb);
//                        }
//            root->insertEndChild(backend);
//        }

//        {
//            auto ne = TE::create("NodeEditor");
//            for (auto &c : loaded->childs())
//                if (c->Value() == "NodeEditor")
//                    for (auto &n : c->childs())
//                        if (n->Value() == "NotEngine" || n->Value() == "DataNode")
//                        {
//                            auto node = TE::create("Node");
//                            node->addAttribute("name", n->attributes().at("name"));
//                            node->addAttribute("position", n->attributes().at("position"));
//                            node->addAttribute("size", n->attributes().at("size"));
//                            ne->insertEndChild(node);
//                        }
//            root->insertEndChild(ne);
//        }

//        {
//            auto cg = TE::create("CustomGui");
//            for (auto &c : loaded->childs())
//                if (c->Value() == "CustomGui")
//                    for (auto &e : c->childs())
//                    {
//                        auto ne = TE::create(e->Value());
//                        for (auto &kv : e->attributes())
//                        {
//                            auto key = kv.first == "id" ? "window" : kv.first;
//                            ne->addAttribute(key, kv.second);
//                        }
//                        cg->insertEndChild(ne);
//                    }
//            root->insertEndChild(cg);
//        }

//        // debug
//        // dumpTree(root, std::cout);
//        return root;
//    }

//private:
//    std::vector<core::helper::TreeElement::SPtr> m_required_plugins;
//    std::vector<core::helper::TreeElement::SPtr> m_data_node;
//    std::vector<core::helper::TreeElement::SPtr> m_task_node;
//};

//int nogroup_comapt = CompatibilityFactory::add_compatibility<Nogroup_Compatibility>("1.0");

//}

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
        auto assist = sofaplugin::BaseAssistSofaObject::toAssist(m_node);
        for (auto it = assist->getConnectableIterator();!it->end();it->next()) {
            core::BaseConnectable * pin = it->get();
            if (pin->getName() == name) return pin;
        }

        auto it_data = m_node->getDataAliases().find(name);
        if (it_data == m_node->getDataAliases().cend()) return NULL;

        return assist->export_wrapper(it_data->second).get();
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

    OldConnection(core::helper::TreeElement::SPtr c, std::map<size_t,InternalNode::SPtr> & m)
    : m_connection(c)
    , m_map(m) {}

    bool load() {
        std::string dst_id(m_connection->Attribute("dst_id"));
        std::string dst_pin(m_connection->Attribute("dst_pin"));
        std::string src_id(m_connection->Attribute("src_id"));
        std::string src_pin(m_connection->Attribute("src_pin"));
        std::string src_type(m_connection->Attribute("src_type"));

        auto it_src = m_map.find(std::stoull(src_id));
        if (it_src == m_map.cend()) {
            m_error = " no source node with id " + std::stoull(src_id);
            return false;
        }

        auto it_dst = m_map.find(std::stoull(dst_id));
        if (it_dst == m_map.cend()) {
            m_error = " no dest node with id " + std::stoull(dst_id);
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
    core::helper::TreeElement::SPtr m_connection;
    std::map<size_t,InternalNode::SPtr> & m_map;
    std::string m_error;
};



class XMLCompatibility {
public:
    typedef std::shared_ptr<XMLCompatibility> SPtr;


    void load_data(core::helper::TreeElement::SPtr e) {
       assist::core::BaseObjectDescription arg;

       e->getAttribute("classname",arg.className);
       e->getAttribute("template",arg.templateName);
       e->getAttribute("namespace",arg.namespaceName);

       std::string id;
       e->getAttribute("id",id);
       e->delAttribute("id");
       e->delAttribute("classname");

       core::BaseDataNode::SPtr dataNode = std::dynamic_pointer_cast<core::BaseDataNode>(core::ObjectFactory::create(&arg));
       if (! dataNode) {
           std::cerr << "Error cannot create Data with type " << arg.className << std::endl;
           return ;
       }

       core::Context::getRootContext()->addNode(dataNode);
       size_t load_id = std::stoull(id);
       m_map_id[load_id] = AssistInternalNode::SPtr(new AssistInternalNode(dataNode));

       xml::XMLFactory::load(dataNode,e);
    }

    void load_node(core::helper::TreeElement::SPtr e) {
       assist::core::BaseObjectDescription arg;

       arg.className = e->Value();
       e->getAttribute("template",arg.templateName );
       e->getAttribute("namespace",arg.namespaceName);

       std::string id;
       e->getAttribute("id",id);
       e->delAttribute("id");

       core::BaseNode::SPtr obj = core::ObjectFactory::create(&arg);
       if (obj == NULL) {
           std::cerr << "Error cannot create Task with type " << arg.className << std::endl;
           return;
       }
       size_t load_id = std::stoull(id);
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

    void parse_sofa_name(std::map<std::string,unsigned> & map, core::helper::TreeElement::SPtr e) {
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

        if (filename == scene) return; //already initialized

        sofa::helper::system::DataRepository.addLastPath(scene);

        // sofa::simulation::Node::SPtr root = sofa::simulation::node::load(scene);
        // if (root == NULL)
        // {
        //    std::cout << "Error loadling sofa file : " << scene << std::endl;
        //    return;
        // }

        // //    //        m_node = root;
        // while (root->object.size()) sofa->getSofaObject()->moveObject(root->object[0]);
        // while (root->child.size()) { sofa->getSofaObject()->moveChild(root->child[0]); }

       auto sofa_scn = xml::XmlLoader::load_document(scene);
       if (sofa_scn) {
           std::map<std::string,unsigned> tmp_name;
           for (auto it = sofa_scn->childs().cbegin();it!=sofa_scn->childs().cend();it++)    {
               parse_sofa_name(tmp_name,*it);
           }
           xml::XMLFactory::load(sofa.get(),typeid(sofaplugin::SofaRoot),sofa_scn);
       }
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

    void load_sofa_connection(core::helper::TreeElement::SPtr e) {
        for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
            if((*it)->Value() != "Connection") {
                std::cerr << "Cannot read internal connection with value " << (*it)->Value() << std::endl;
                continue;
            }

            OldConnection::SPtr l(new OldConnection(*it,m_map_id));
            ConnectionLoading::add(l);
        }
    }

    void load_sofa(core::helper::TreeElement::SPtr e) {
       assist::core::BaseObjectDescription arg;

       arg.className = e->Value();
       std::string filename;
       e->getAttribute("filename",filename);
       e->delAttribute("filename");

       std::string id;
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
       load_sofa_scene(obj,filename);

       size_t load_id = std::stoull(id);
       m_map_id[load_id] = AssistInternalNode::SPtr(new AssistInternalNode(obj));

       set_sofa_id(load_id,obj->getSofaObject());

       for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
           load_sofa_connection(*it);
       }
    }


    void load_model(core::helper::TreeElement::SPtr rootElement) {
        //load plugins
        for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

           // get the name attribute of student
           if (e->Value() != std::string("RequiredPlugin")) continue;

           if (e->Attribute("plugin")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("plugin"));
           else if (e->Attribute("pluginName")) assist::core::helper::PluginRepository::load_plugin(e->Attribute("pluginName"));
        }

        //Second pass (creation of data)
        for (unsigned i=0;i<rootElement->childs().size();i++) {
            core::helper::TreeElement::SPtr e = rootElement->childs()[i];

            if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;

            if(std::string(e->Value()) == std::string("DataNode")) {
                load_data(e);
            }
        }

        //Last pass (creation of every node)
        for (unsigned i=0;i<rootElement->childs().size();i++) {
            core::helper::TreeElement::SPtr e = rootElement->childs()[i];

            if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;
            if(std::string(e->Value()) == std::string("DataNode")) continue;

            if(std::string(e->Value()) == std::string("SofaRoot")) load_sofa(e);
            else load_node(e);
        }

        ConnectionLoading::load_connections();
    }

    core::helper::TreeElement::SPtr convert_node_ed(core::helper::TreeElement::SPtr loaded) {

        auto res = core::helper::TreeElement::create("NodeEditor");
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

            auto intenral = core::helper::TreeElement::create("Node");
            for (auto a=e->attributes().cbegin();a!=e->attributes().cend();a++) {
                if (a->first == "id") continue;
                if (a->first == "template") continue;
                if (a->first == "className") continue;
                intenral->setAttribute(a->first,a->second);
            }
            res->insertEndChild(intenral);
        }
        return res;
    }

    core::helper::TreeElement::SPtr convert_customgui(core::helper::TreeElement::SPtr loaded) {
        auto res = core::helper::TreeElement::create("CustomGui");
        for (auto it=loaded->childs().cbegin();it!=loaded->childs().cend();it++) {
            if ((*it)->Value() == "GLRenderingFrame") {
                (*it)->setValue("OpenGlViewer");
            }
            (*it)->delAttribute("id");

            res->insertEndChild(*it);
        }
        return res;
    }

    core::helper::TreeElement::SPtr convert_view(core::helper::TreeElement::SPtr loaded) {
        auto res = core::helper::TreeElement::create("Node");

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
