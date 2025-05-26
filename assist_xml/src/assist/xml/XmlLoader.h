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
#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

class XmlLoader {
public:

    // static const char * version(const std::string filename);

    static std::string version(const std::string &filename);


    static TreeElement::SPtr load_document(const std::string filename);

    static bool save_document(TreeElement::SPtr root, const std::string filename);

};

static inline bool load_context_model(const std::string & filename) {
    TreeElement::SPtr loaded = XmlLoader::load_document(filename);
    if (! loaded) {
        std::cerr << "Cannot read flow file : " << filename << std::endl;
        return false;
    }

    auto connection_loading = ConnectionLoading::allocate();

    assist::core::helper::FileRepository::setScenePath(filename);

    assist::core::Context::getRootContext()->clear();

    bool success = XMLFactory::load(assist::core::Context::getRootContext(),loaded);

    if (! success) {
        std::cerr << "Context not loaded" << std::endl;
        return false;
    }

    ConnectionLoading::load_connections();
    connection_loading = NULL;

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

    TreeElement::SPtr loaded_view = assist::xml::XmlLoader::load_document(viewfile);
    if (! loaded_view) {
        std::cerr << "Cannot read view flow file : " << viewfile << std::endl;
        return false;
    }

    return assist::xml::XMLFactory::load(&assist::core::Context::getRootContext()->internalData(),loaded_view);
}

static inline bool save_context_model(const std::string &filename) {
    TreeElement::SPtr root = TreeElement::create("Node"); // first level (i.e. Factory) will be ignored when save document
    bool saved = assist::xml::XMLFactory::save(assist::core::Context::getRootContext(), root);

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

    TreeElement::SPtr view = TreeElement::create("View"); // first level (i.e. Factory) will be ignored when save document

    bool saved_view = assist::xml::XMLFactory::save(&assist::core::Context::getRootContext()->internalData(), view);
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
