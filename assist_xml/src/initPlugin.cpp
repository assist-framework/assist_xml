#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/Context.h>
#include <assist/ast/AstParser.h>
#include <assist/ast/AstFactory.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::ast {

static bool load_context_model(AstRootElement::SPtr root) {
    if (root->getContext().size() != 1) {
        std::cerr << "[AST] Root context must have only on context node" << std::endl;
        return false;
    }

    bool success = AstLoadFactory::invoke(assist::core::Context::getRootContext(),
                                          root->getContext()[0].get());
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


static AstRootElement::SPtr save_context_model() {
    AstRootElement::SPtr root = AstRootElement::create();

    auto main_node = AstContextElement::create("Node");
    if (!AstSaveFactory::invoke(assist::core::Context::getRootContext(), main_node.get())) {
        std::cerr << "[AST] Cannot save Context" << std::endl;
        return NULL;
    }

    root->addContext(main_node);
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

