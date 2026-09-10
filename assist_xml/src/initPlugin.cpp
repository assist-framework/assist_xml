#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/Context.h>
#include <assist/ast/AstParser.h>
#include <assist/ast/AstFactory.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::ast {

//static bool load_context_model(AstRootElement::SPtr root) {
//    if (! AstLoadFactory::invoke(assist::core::RootContext::getRootContext(),
//                                 root.get())) {
//        std::cerr << "[AST] Context not loaded" << std::endl;
//        return false;
//    }

//    return true;
//}


//static AstRootElement::SPtr save_context_model() {
//    AstRootElement::SPtr root = AstRootElement::create();

//    if (!AstSaveFactory::invoke(assist::core::RootContext::getRootContext(), root.get())) {
//        std::cerr << "[AST] Cannot save Context" << std::endl;
//        return NULL;
//    }

//    return root;
//}


//static void initPlugin(void) __attribute__((constructor));
//static void initPlugin(void) {
//    XmlLoader::add_loader("model",&load_context_model,&save_context_model,".flow",false,true);
//    assist::core::helper::PluginRepository::update_libraries();

//    const std::string & scene = core::helper::FileRepository::getScenePath();
//    XmlLoader::load_document(scene);

// //    XmlLoader::load_document(scene);

// //
//}

}

