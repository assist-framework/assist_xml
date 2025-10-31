#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XmlLoader.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::xml {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    assist::core::helper::PluginRepository::update_libraries();

    const std::string & scene = core::helper::FileRepository::getScenePath();
    if (assist::xml::load_context_model(scene)) {
        assist::xml::load_context_view();
    } else {
        std::cerr << "Cannot load model for file " << scene << std::endl;
    }

}

}

