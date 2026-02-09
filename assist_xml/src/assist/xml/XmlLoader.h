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

    // static const char * version(const std::string filename);

    static std::string version(const std::string &filename);

    static RootTreeElement::SPtr load_document(const std::string& filename);

    static bool save_document(RootTreeElement::SPtr root, const std::string& filename);

    void clear() { m_loaded.clear(); }

    void add(const std::string & name,RootTreeElement::SPtr loaded) { m_loaded[name] = loaded; }

    const std::map<std::string,RootTreeElement::SPtr> & getLoaders() { return m_loaded; }

private:
    std::map<std::string,RootTreeElement::SPtr> m_loaded;
};

static inline bool load_context_model(const std::string & filename) {
    RootTreeElement::SPtr loaded = XmlLoader::load_document(filename);
    if (! loaded) {
        std::cerr << "Cannot read flow file : " << filename << std::endl;
        return false;
    }

    assist::core::helper::FileRepository::setScenePath(filename);

    assist::core::Context::getRootContext()->clear();
    auto xml_loader = assist::core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
    xml_loader->clear();
    xml_loader->add("model",loaded);

    bool success = XMLLoadFactory::invoke(assist::core::Context::getRootContext(),loaded.get());

    if (! success) {
        std::cerr << "Context not loaded" << std::endl;
        return false;
    }

    loaded->load_connections();

    //Last pass to initialize the datas
    // initializeDataFromXML(rootElement);
    assist::core::Context::getRootContext()->initContext();


    return true;
}

static inline bool load_context_view() {
    const std::string filename = assist::core::helper::FileRepository::getScenePath();

    std::string viewfile;
    if(assist::core::helper::FileRepository::getParentDirectory(filename) == "") { //if empty, no / at start
        viewfile = "." + assist::core::helper::FileRepository::fileName(filename) + std::string(".view");
    } else {
        viewfile = assist::core::helper::FileRepository::getParentDirectory(filename) + "/." +
                   assist::core::helper::FileRepository::fileName(filename) + std::string(".view");
    }

    RootTreeElement::SPtr loaded_view = assist::xml::XmlLoader::load_document(viewfile);
    if (! loaded_view) {
        std::cerr << "Cannot read view flow file : " << viewfile << std::endl;
        return false;
    }

    auto xml_loader = assist::core::Context::getRootContext()->internalData().get_or_create<XmlLoader>();
    xml_loader->add("view",loaded_view);

    return assist::xml::XMLLoadFactory::invoke(&assist::core::Context::getRootContext()->internalData(),loaded_view.get());
}

static inline bool save_context_model(const std::string &filename) {
    RootTreeElement::SPtr root = RootTreeElement::create("Node"); // first level (i.e. Factory) will be ignored when save document
    bool saved = assist::xml::XMLSaveFactory::invoke(assist::core::Context::getRootContext(), root.get());

    if (!saved)
    {
        std::cerr << "Cannot save Context" << std::endl;
        return false;
    }

    bool success = assist::xml::XmlLoader::save_document(root, filename);

    if (!success)
    {
        std::cerr << "Cannot save file " << filename << std::endl;
        return false;
    }

    assist::core::helper::FileRepository::setScenePath(filename);
    std::cout << filename << " saved" << std::endl;

    return true;
}

static inline bool save_context_view() {
    const std::string filename = assist::core::helper::FileRepository::getScenePath();

    std::string viewfile;
    if (core::helper::FileRepository::getParentDirectory(filename) == "") // if empty, no / at start
    {
        viewfile = "." + core::helper::FileRepository::fileName(filename) + std::string(".view");
    }
    else
    {
        viewfile = core::helper::FileRepository::getParentDirectory(filename) + "/." +
                   core::helper::FileRepository::fileName(filename) + std::string(".view");
    }

    RootTreeElement::SPtr view = RootTreeElement::create("View"); // first level (i.e. Factory) will be ignored when save document

    bool saved_view = assist::xml::XMLSaveFactory::invoke(&assist::core::Context::getRootContext()->internalData(), view.get());
    if (!saved_view) {
        std::cerr << "Cannot save View Context" << std::endl;
        return false;
    }

    bool success_view = assist::xml::XmlLoader::save_document(view, viewfile);

    if (!success_view)
    {
        std::cerr << "Cannot save view file " << viewfile << std::endl;
        return false;
    }

    std::cout << viewfile << " saved" << std::endl;

    return true;
}


}
