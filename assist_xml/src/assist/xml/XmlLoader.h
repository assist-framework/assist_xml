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
    typedef std::function<RootTreeElement::SPtr(RootTreeElement::SPtr )> SaveFunction;

    class Loader {
        friend class XmlLoader;
    public:

        Loader(const std::string & n,LoadFunction l,SaveFunction s,bool hide,const std::string & suf,bool i)
        : name(n)
        , load_func(l)
        , save_func(s)
        , sufix(suf)
        , hide_file(hide)
        , loaded_root(NULL)
        , m_incremental_save(i)
        {}

        RootTreeElement::SPtr internal_load(const std::string & scene) {
            std::string filename = normalize(scene);
            return XmlLoader::do_load_document(filename);
        }

        RootTreeElement::SPtr internal_save() const {
            auto res = save_func(loaded_root);
            if (m_incremental_save) return incremental_save(loaded_root,res);
            return res;
        }

        bool load(const std::string & scene) {
            auto r = internal_load(scene);
            if (! r) return false;
            return store_in_assist(r);
        }

        bool save(const std::string & scene) {
            std::string filename = normalize(scene);
            auto new_save = internal_save();
            loaded_root = new_save;
            return XmlLoader::do_save_document(loaded_root,filename);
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

        bool & get_incremental_save() const { return m_incremental_save; }


    private:
        std::string name;
        LoadFunction load_func;
        SaveFunction save_func;
        std::string sufix;
        bool hide_file;
        RootTreeElement::SPtr loaded_root;
        mutable bool m_incremental_save;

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

    static Loader * add_loader(const std::string & name,LoadFunction l,SaveFunction s,const std::string & suf,bool hide,bool i) {
        auto xml_loader = core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
        xml_loader->m_loaders.push_back(Loader(name,l,s,hide,suf,i));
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

    static RootTreeElement::SPtr incremental_save(RootTreeElement::SPtr loaded,RootTreeElement::SPtr saved);

private:
    std::vector<Loader> m_loaders;

    static std::string version(const std::string &filename);
};

}
