#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/visual/GlfwBackend.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/xml/XmlCompatibility.h>
#include <assist/visual/NodeEditor.h>

namespace assist::xml {

static inline int assist_main(int argc, char* argv[]) {
    auto backend = assist::core::Context::getRootContext()->internalData().get_or_create<assist::visual::Backend>();
    backend->setBackend(assist::visual::GlfwBackend::getBackend());

    auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImguiWindow>("assist_xml_compat", 25);
    if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;

    assist::core::helper::PluginRepository::auto_load();

    if (argc==1) ;
    else if (argc>=2)
    {
        assist::core::helper::FileRepository::setScenePath(argv[1]);

        assist::xml::TreeElement::SPtr loaded = assist::xml::XmlLoader::load_document(argv[1]);
        if (! loaded) {
            std::cerr << "Cannot read flow file : " << argv[1] << std::endl;
            return 1;
        }

        assist::xml::XMLCompatibility compat;

        auto connection_loading = ConnectionLoading::allocate();

        compat.load_model(loaded);

        ConnectionLoading::load_connections();
        connection_loading = NULL;



        //Last pass to initialize the datas
        // initializeDataFromXML(rootElement);

        std::string viewfile;
        if(assist::core::helper::FileRepository::getParentDirectory(argv[1]) == "") { //if empty, no / at start
            viewfile = "." + assist::core::helper::FileRepository::fileName(argv[1]) + std::string(".view");
        } else {
            viewfile = assist::core::helper::FileRepository::getParentDirectory(argv[1]) + "/." +
                       assist::core::helper::FileRepository::fileName(argv[1]) + std::string(".view");
        }

        TreeElement::SPtr loaded_view = assist::xml::XmlLoader::load_document(viewfile);
        if (loaded_view) {
            auto new_view = compat.convert_view(loaded_view);
            assist::xml::XMLFactory::load(&assist::core::Context::getRootContext()->internalData(),new_view);
        } else {
            std::cerr << "Cannot read view flow file : " << viewfile << std::endl;
        }

        std::string parent_dir = assist::core::helper::FileRepository::getParentDirectory(argv[1]);
        std::string file_name = assist::core::helper::FileRepository::fileName_NoExt(argv[1]);

        if (parent_dir.empty()) save_context_model(file_name + "_conv.flow");
        else save_context_model(parent_dir + "/" + file_name + "_conv.flow");

        save_context_view();

        assist::core::Context::getRootContext()->initContext();

        assist::core::helper::Scheduler::start();
        std::cout << "End main thread..." << std::endl;
        return 0;
    }

    return 1;
}

}

int main(int argc, char* argv[]) {
    return assist::xml::assist_main(argc,argv);
}

