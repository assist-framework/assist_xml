#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XmlLoader.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::xml {


static bool load_context_model(RootTreeElement::SPtr root) {
    assist::core::Context::getRootContext()->clear();

    bool success = XMLLoadFactory::invoke(assist::core::Context::getRootContext(),root.get());

    if (! success) {
        std::cerr << "Context not loaded" << std::endl;
        return false;
    }

    root->load_connections();

    //Last pass to initialize the datas
    // initializeDataFromXML(rootElement);
    assist::core::Context::getRootContext()->initContext();

    return true;
}


static RootTreeElement::SPtr save_context_model(RootTreeElement::SPtr loaded) {
    RootTreeElement::SPtr root = RootTreeElement::create("Node"); // first level (i.e. Factory) will be ignored when save document
    bool saved = assist::xml::XMLSaveFactory::invoke(assist::core::Context::getRootContext(), root.get());

    if (!saved)
    {
        std::cerr << "Cannot save Context" << std::endl;
        return NULL;
    }

    return xml::XmlLoader::incremental_save(loaded,root);
}


static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    XmlLoader::add_loader("model",&load_context_model,&save_context_model,".flow",false);
    assist::core::helper::PluginRepository::update_libraries();

    const std::string & scene = core::helper::FileRepository::getScenePath();
    XmlLoader::load_document(scene);

//    XmlLoader::load_document(scene);

//
}

}

