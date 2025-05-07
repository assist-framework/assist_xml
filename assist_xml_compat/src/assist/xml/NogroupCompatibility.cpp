#include <iostream>
#include <assist/core/helper/Scheduler.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlCompatibility.h>

namespace assist::xml
{

class Nogroup_Compatibility : public XMLCompatibility
{
public:
    typedef std::shared_ptr<Nogroup_Compatibility> SPtr;

    // core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded) override {

    //     //write:
    //     //auto res = core::helper::TreeElement::create("DataNode"); // create a tree
    //     //auto rt = core::helper::TreeElement::create(loaded->Value()); // create a tree
    //     //rt->addAttribute("dst_type","OUTPUT")

    //     //auto c = core::helper::TreeElement::create(...)
    //     //rt->insertEndChild(c);

    //     //read
    //     //loaded->Value() // get name of tree elem
    //     //loaded->attributes()  ==> map<string,string>
    //     //loaded->childs() ==> vector<core::helper::TreeElement::SPtr>
    //     for (unsigned i=0;i<loaded->childs().size();i++) {
    //         std::cout << loaded->childs()[i]->Value() << std::endl;
    //     }
    //     return loaded;
    // }

    static void dumpTree(const core::helper::TreeElement::SPtr &e, std::ostream &os, int indent = 0)
    {
        std::string i(indent, ' ');
        os << i << "<" << e->Value();
        for (auto &kv : e->attributes())
            os << " " << kv.first << "=\"" << kv.second << "\"";
        auto &kids = e->childs();
        if (kids.empty())
        {
            os << " />\n";
        }
        else
        {
            os << ">\n";
            for (auto &c : kids)
                dumpTree(c, os, indent + 2);
            os << i << "</" << e->Value() << ">\n";
        }
    }

    core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded)
    {
        using TE = core::helper::TreeElement;
        using SPtr = TE::SPtr;
        using Map = std::unordered_map<std::string, std::string>;

        Map idToName;
        for (auto &c : loaded->childs())
        {
            if (c->Value() == "DataNode")
            {
                auto id = c->attributes().at("id");
                auto name = c->attributes().at("name");
                std::cout << "id: " << id << " name: " << name << std::endl;
                idToName[id] = name;
            }
        }

        auto root = TE::create("Root");

        for (auto &c : loaded->childs())
        {
            if (c->Value() == "RequiredPlugin")
            {
                auto plugin = TE::create("RequiredPlugin");
                plugin->addAttribute("plugin",
                                     c->attributes().at("plugin"));
                root->insertEndChild(plugin);
            }
        }
        // {
        //     auto p = TE::create("RequiredPlugin");
        //     p->addAttribute("plugin", "assist_xml");
        //     root->insertEndChild(p);
        // }

        {
            auto dataRoot = TE::create("DataNode");
            for (auto &c : loaded->childs())
            {
                if (c->Value() == "DataNode")
                {
                    auto cls = c->attributes().at("classname"); // i will replace it with "bool"
                    auto name = c->attributes().at("name");
                    auto leaf = TE::create(cls);
                    leaf->addAttribute("name", name);
                    for (auto &kv : c->attributes()) {
                        if (kv.first != "classname" && kv.first != "name" && kv.first != "id") {
                            leaf->addAttribute(kv.first, kv.second);
                        }
                    }

                    dataRoot->insertEndChild(leaf);
                }
            }
            root->insertEndChild(dataRoot);
        }

        for (auto &c : loaded->childs())
        {

            auto name = c->attributes().at("name");
            auto ns = c->attributes().at("namespace");
            std::string out;
            std::string in;
            for (auto &cc : c->childs())
                if (cc->Value() == "Connection"){
                    in = "@" + idToName[cc->attributes().at("src_id")];
                    out = "@" + idToName[cc->attributes().at("dst_id")];}

            auto ne = TE::create(c->Value());
            ne->addAttribute("name", name);
            // ne->addAttribute("namespace", ns);
            if (in != "@")
                ne->addAttribute("input", in);
            if (out != "@")
                ne->addAttribute("output", out);

            for (auto &kv : c->attributes()) {
                if (kv.first != "src_id" && kv.first != "name" && kv.first != "id" && kv.first != "dst_id") {
                    ne->addAttribute(kv.first, kv.second);
                }
            }
            
            root->insertEndChild(ne);

        }

        {
            // process top‐level Connection elements: assign input/output to the referenced nodes
            for (auto &c : loaded->childs()) {
                if (c->Value() == "Connection") {
                    auto srcId  = c->attributes().at("src_id");
                    auto dstId  = c->attributes().at("dst_id");
                    auto srcName = idToName[srcId];
                    auto dstName = idToName[dstId];
                    for (auto &node : root->childs()) {
                        auto it = node->attributes().find("name");
                        if (it == node->attributes().end()) 
                            continue;
                        if (it->second == srcName)
                            node->addAttribute("output", "@" + dstName);
                        if (it->second == dstName)
                            node->addAttribute("input", "@" + srcName);
                    }
                }
            }
        }

        

        // dumpTree(root, std::cout);
        return root;
    }

    core::helper::TreeElement::SPtr convert_view(core::helper::TreeElement::SPtr loaded)
    {
        using TE = core::helper::TreeElement;
        using SPtr = TE::SPtr;

        auto root = TE::create("Root");

        {
            auto backend = TE::create("Backend");
            for (auto &c : loaded->childs())
                if (c->Value() == "Backend")
                    for (auto &gb : c->childs())
                        if (gb->Value() == "GlfwBackend")
                        {
                            auto ngb = TE::create("GlfwBackend");
                            for (auto &ew : gb->childs())
                                if (ew->Value() == "ExternalWindow")
                                {
                                    auto w = TE::create("Window");
                                    for (auto &kv : ew->attributes())
                                        w->addAttribute(kv.first, kv.second);
                                    ngb->insertEndChild(w);
                                }
                            backend->insertEndChild(ngb);
                        }
            root->insertEndChild(backend);
        }

        {
            auto ne = TE::create("NodeEditor");
            for (auto &c : loaded->childs())
                if (c->Value() == "NodeEditor")
                    for (auto &n : c->childs())
                        if (n->Value() == "NotEngine" || n->Value() == "DataNode")
                        {
                            auto node = TE::create("Node");
                            node->addAttribute("name", n->attributes().at("name"));
                            node->addAttribute("position", n->attributes().at("position"));
                            node->addAttribute("size", n->attributes().at("size"));
                            ne->insertEndChild(node);
                        }
            root->insertEndChild(ne);
        }

        {
            auto cg = TE::create("CustomGui");
            for (auto &c : loaded->childs())
                if (c->Value() == "CustomGui")
                    for (auto &e : c->childs())
                    {
                        auto ne = TE::create(e->Value());
                        for (auto &kv : e->attributes())
                        {
                            auto key = kv.first == "id" ? "window" : kv.first;
                            ne->addAttribute(key, kv.second);
                        }
                        cg->insertEndChild(ne);
                    }
            root->insertEndChild(cg);
        }

        // debug
        // dumpTree(root, std::cout);
        return root;
    }

private:
    std::vector<core::helper::TreeElement::SPtr> m_required_plugins;
    std::vector<core::helper::TreeElement::SPtr> m_data_node;
    std::vector<core::helper::TreeElement::SPtr> m_task_node;
};

int nogroup_comapt = CompatibilityFactory::add_compatibility<Nogroup_Compatibility>("1.0");

}
