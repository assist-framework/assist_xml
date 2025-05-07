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

static inline bool save_file(const std::string & filename) {
    assist::core::helper::TreeElement::SPtr root = assist::core::helper::TreeElement::create("Node");//first level (i.e. Factory) will be ignored when save document
    bool saved = assist::xml::XMLFactory::save(assist::core::Context::getRootContext(),root);

    if (! saved) {
        std::cerr << "Cannot save Context" << std::endl;
        return false;
    }

    bool success = assist::xml::XmlLoader::save_document(root,filename);

    if (!success) {
        std::cerr << "Cannot save file " << filename << std::endl;
        return false;
    }

    std::cout << filename << " saved" << std::endl;

    std::string viewfile;
    if(assist::core::helper::FileRepository::getParentDirectory(filename) == "") //if empty, no / at start
    {
        viewfile = "." + assist::core::helper::FileRepository::fileName(filename) + std::string(".view");
    }
    else
    {
        viewfile = assist::core::helper::FileRepository::getParentDirectory(filename) + "/." +
                               assist::core::helper::FileRepository::fileName(filename) + std::string(".view");
    }

    assist::core::helper::TreeElement::SPtr view = assist::core::helper::TreeElement::create("View");//first level (i.e. Factory) will be ignored when save document
    bool saved_view = assist::xml::XMLFactory::save(&assist::core::Context::getRootContext()->internalData(),view);
    if (! saved_view) {
        std::cerr << "Cannot save View Context" << std::endl;
        return false;
    }

    bool success_view = assist::xml::XmlLoader::save_document(view,viewfile);

    if (!success_view) {
        std::cerr << "Cannot save view file " << viewfile << std::endl;
        return false;
    }

    std::cout << viewfile << " saved" << std::endl;

    return true;
}

static int s_schedul;

int main(int argc, char* argv[]) {
//    assist::core::Context * ctx = assist::core::Context::getRootContext();
    auto backend = assist::core::Context::getRootContext()->internalData().get_or_create<assist::visual::Backend>();
    backend->setBackend(assist::visual::GlfwBackend::getBackend());

    auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImguiWindow>("Assist blueprint", 25);
    if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;

    assist::core::helper::PluginRepository::auto_load();

    if (argc==1) ;
    else if (argc>=2)
    {
        assist::core::helper::FileRepository::setScenePath(argv[1]);

        assist::core::helper::TreeElement::SPtr loaded = assist::xml::XmlLoader::load_document(argv[1]);
        if (! loaded) {
            std::cerr << "Cannot read flow file : " << argv[1] << std::endl;
            return 1;
        }

        assist::xml::XMLCompatibility compat;

        compat.load_model(loaded);

        std::string viewfile;
        if(assist::core::helper::FileRepository::getParentDirectory(argv[1]) == "") { //if empty, no / at start
            viewfile = "." + assist::core::helper::FileRepository::fileName(argv[1]) + std::string(".view");
        } else {
           viewfile = assist::core::helper::FileRepository::getParentDirectory(argv[1]) + "/." +
                                  assist::core::helper::FileRepository::fileName(argv[1]) + std::string(".view");
        }

        assist::core::helper::TreeElement::SPtr loaded_view = assist::xml::XmlLoader::load_document(viewfile);
        if (loaded_view) {
            auto new_view = compat.convert_view(loaded_view);
            assist::xml::XMLFactory::load(&assist::core::Context::getRootContext()->internalData(),new_view);
        } else {
            std::cerr << "Cannot read view flow file : " << viewfile << std::endl;
        }


        std::string parent_dir = assist::core::helper::FileRepository::getParentDirectory(argv[1]);
        std::string file_name = assist::core::helper::FileRepository::fileName_NoExt(argv[1]);

        assist::visual::NodeEditor::getContext()->update();

        if (parent_dir.empty()) save_file(file_name + "_conv.flow");
        else save_file(parent_dir + "/" + file_name + "_conv.flow");
        assist::core::helper::Scheduler::removeScheduler(&s_schedul);


        assist::core::helper::Scheduler::start();
        std::cout << "End main thread..." << std::endl;
        return 0;
    }

}

