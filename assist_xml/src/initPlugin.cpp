#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/Context.h>
#include <assist/treeio/TreeIOParser.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::treeio {

static bool load_context_model(RootTreeElement::SPtr root) {
    assist::core::Context::getRootContext()->clear();

    bool success = TreeIOLoadFactory::invoke(assist::core::Context::getRootContext(),root.get());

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


static RootTreeElement::SPtr save_context_model() {
    RootTreeElement::SPtr root = RootTreeElement::create("Node"); // first level (i.e. Factory) will be ignored when save document
    bool saved = TreeIOSaveFactory::invoke(assist::core::Context::getRootContext(), root.get());

    if (!saved)
    {
        std::cerr << "Cannot save Context" << std::endl;
        return NULL;
    }

    return root;
}


// static void initPlugin(void) __attribute__((constructor));
// static void initPlugin(void) {
//     XmlLoader::add_loader("model",&load_context_model,&save_context_model,".flow",false,true);
//     assist::core::helper::PluginRepository::update_libraries();

//     const std::string & scene = core::helper::FileRepository::getScenePath();
//     XmlLoader::load_document(scene);

// //    XmlLoader::load_document(scene);

// //
// }

}

