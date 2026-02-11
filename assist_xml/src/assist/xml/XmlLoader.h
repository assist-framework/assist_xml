#pragma once

#include <string>
#include <vector>
#include <set>
#include <memory>
#include <map>
#include <iostream>
#include <ostream>
#include <sstream>
#include <assist/xml/TreeElement.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/Context.h>

namespace assist::xml {

class XmlLoader : public core::InternalData {
public:
    typedef std::function<bool(RootTreeElement::SPtr root)> LoadFunction;
    typedef std::function<RootTreeElement::SPtr()> SaveFunction;

    class Loader {
        friend class XmlLoader;
    public:

        Loader(const std::string & n,LoadFunction l,SaveFunction s,bool hide,const std::string & suf)
        : name(n)
        , load_func(l)
        , save_func(s)
        , sufix(suf)
        , hide_file(hide)
        , loaded_root(NULL)
        {}

        RootTreeElement::SPtr internal_load(const std::string & scene) {
            std::string filename = normalize(scene);
            return XmlLoader::do_load_document(filename);
        }

        RootTreeElement::SPtr internal_save() const {
            return save_func();
        }

        bool load(const std::string & scene) {
            auto r = internal_load(scene);
            if (! r) return false;
            return store_in_assist(r);
        }

        bool save(const std::string & scene) {
            std::string filename = normalize(scene);
            return XmlLoader::do_save_document(internal_save(),filename);
        }

        std::string normalize(const std::string& fn) const {
            namespace fs = std::filesystem;

            fs::path input(fn);
            fs::path parent = input.parent_path();
            std::string filename = input.filename().string();

            // ---- Smart suffix handling ----
            // We look for the longest overlap between:
            //  - the end of the filename
            //  - the beginning of the suffix
            // and only append the missing part
            if (!sufix.empty()) {

                size_t maxOverlap = 0;
                size_t maxCheck = std::min(filename.size(), sufix.size());

                for (size_t i = 1; i <= maxCheck; ++i) {
                    if (filename.compare(filename.size() - i, i, sufix, 0, i) == 0) {
                        maxOverlap = i;
                    }
                }

                // Append only the non-overlapping part of the suffix
                filename += sufix.substr(maxOverlap);
            }

            // ---- Hidden file handling ----
            // If hide_file is enabled, prepend '.' to the filename
            if (hide_file && !filename.empty() && filename[0] != '.') {
                filename = "." + filename;
            }

            // ---- Path reconstruction ----
            fs::path result = parent.empty() ? fs::path(filename) : parent / filename;
            return result.string();
        }

        RootTreeElement::SPtr getLoaded() const { return loaded_root; }

        const std::string & getName() const { return name; }




    private:
        std::string name;
        LoadFunction load_func;
        SaveFunction save_func;
        std::string sufix;
        bool hide_file;
        RootTreeElement::SPtr loaded_root;

        bool store_in_assist(RootTreeElement::SPtr root) {
            if (load_func(root)) {
                loaded_root = root;
                return true;
            }
            return false;
        }

    };


    static bool load_document(const std::string & scene) {
        assist::core::helper::FileRepository::setScenePath(scene);
        auto l = core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
        for (auto it = l->m_loaders.begin();it != l->m_loaders.end(); it++) {
            if (! (*it).load(scene)) return false;
        }
        return true;
    }

    static bool save_document(const std::string & scene) {
        assist::core::helper::FileRepository::setScenePath(scene);
        auto l = core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
        for (auto it = l->m_loaders.begin();it != l->m_loaders.end(); it++) {
           if (! (*it).save(scene)) return false;
        }
        return true;
    }

    static Loader * add_loader(const std::string & name,LoadFunction l,SaveFunction s,const std::string & suf,bool hide) {
        auto xml_loader = core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
        xml_loader->m_loaders.push_back(Loader(name,l,s,hide,suf));
        return &xml_loader->m_loaders[xml_loader->m_loaders.size()-1];
    }

    static const std::vector<Loader> & getLoaders() {
        auto xml_loader = core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
        return xml_loader->m_loaders;
    }

    static Loader * getLoader(const std::string & name) {
        auto xml_loader = core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
        for (unsigned i=0;i<xml_loader->m_loaders.size();i++) {
            if (xml_loader->m_loaders[i].name == name) return &xml_loader->m_loaders[i];
        }
        std::cerr << "Cannot find loader with name " << name <<std::endl;
        return NULL;
    }

    static RootTreeElement::SPtr do_load_document(const std::string& filename);

    static bool do_save_document(RootTreeElement::SPtr root, const std::string& filename);

    static RootTreeElement::SPtr incremental_save(RootTreeElement::SPtr loaded,RootTreeElement::SPtr saved) {
        auto result = RootTreeElement::create(saved->Value());
        result->bind(saved->getBind());

        // merge children du root
        for (auto baseChild : loaded->all_childs(true))
        {
            if (auto loadedChild = dynamic_cast<TreeElement*>(baseChild))
            {
                // appel merge avec result comme parent
                mergeNode(loadedChild,
                          saved->findFirstChild(loadedChild->Value()),
                          result.get());
            }
            else if (auto comment = dynamic_cast<CommentTreeElement*>(baseChild))
            {
                result->addComment(comment->Value());
            }
            else if (dynamic_cast<NewLineTreeElement*>(baseChild))
            {
                result->addNewLine();
            }
        }

        return result;
    }

private:
    std::vector<Loader> m_loaders;

    static std::string version(const std::string &filename);

    static TreeElement* mergeNode(TreeElement* loaded,TreeElement* saved,TreeElement* parent) {
        // création via API publique
        TreeElement* result = parent->addChild(saved->Value());
        result->bind(saved->getBind());

        // -----------------------
        // MERGE ATTRIBUTS
        // -----------------------

        for (auto attr : saved->attributes(true))
        {
            auto newAttr = result->addAttribute(attr->Value(), attr->get());
            newAttr->bind(attr->getBind());
        }

        for (auto attr : loaded->attributes(true))
        {
            if (!result->Attribute(attr->Value()))
            {
                auto restored = result->addAttribute(attr->Value(), attr->get());
                restored->bind(attr->getBind());
            }
        }

        // -----------------------
        // INDEX DES SAVED
        // -----------------------

        std::unordered_map<assist::core::Base*, TreeElement*> savedIndex;

        for (auto child : saved->childs(true))
            savedIndex[child->getBind()] = child;

        std::set<assist::core::Base*> alreadyUsed;

        // -----------------------
        // REPARCOURIR LOADED (ordre original)
        // -----------------------

        for (auto baseChild : loaded->all_childs(true))
        {
            if (auto loadedChild = dynamic_cast<TreeElement*>(baseChild))
            {
                auto it = savedIndex.find(loadedChild->getBind());

                if (it != savedIndex.end())
                {
                    mergeNode(loadedChild, it->second, result);
                    alreadyUsed.insert(loadedChild->getBind());
                }
                else
                {
                    // supprimé → commentaire
                    result->addComment("DELETED: " + loadedChild->Value());
                }
            }
            else if (auto comment = dynamic_cast<CommentTreeElement*>(baseChild))
            {
                result->addComment(comment->Value());
            }
            else if (dynamic_cast<NewLineTreeElement*>(baseChild))
            {
                result->addNewLine();
            }
        }

        // -----------------------
        // AJOUTER NOUVEAUX
        // -----------------------

        for (auto child : saved->childs(true))
        {
            if (!alreadyUsed.count(child->getBind()))
            {
                mergeNode(child, child, result);
            }
        }

        return result;
    }
};

}
