#include <assist/core/helper/PluginRepository.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/visual/GlfwBackend.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/xml/XmlCompatibility.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "You need to specify the scene to convert" << std::endl;
        return 1;
    }

    assist::core::helper::TreeElement::SPtr loaded = assist::xml::XmlLoader::load_document(argv[1]);
    if (!loaded)
    {
        std::cerr << "Cannot read flow file : " << argv[1] << std::endl;
        return 1;
    }

    std::string version = assist::xml::XmlLoader::version(argv[1]);
    if (version.empty())
    {
        std::cerr << "Version not found !! " << std::endl;
        return 1;
    }

    auto convert = assist::xml::CompatibilityFactory::getCompatibility(version.c_str());
    if (convert == NULL)
    {
        std::cerr << "No compatibility found for version " << version
                  << " avail options are : " << std::endl;
        assist::xml::CompatibilityFactory::printAvail();
        return 1;
    }

    std::string parent_dir = assist::core::helper::FileRepository::getParentDirectory(argv[1]);
    std::string file_name = assist::core::helper::FileRepository::fileName_NoExt(argv[1]);
    std::string save_conv_model;

    if (parent_dir.empty())
        save_conv_model = file_name + "_conv.flow";
    else
        save_conv_model = parent_dir + "/" + file_name + "_conv.flow";

    auto conv_model = convert->convert_model(loaded);
    if (conv_model)
    {
        assist::xml::XmlLoader::save_document(conv_model, save_conv_model);
    }
    else
    {
        std::cerr << "Cannot convert model in " << save_conv_model << std::endl;
        return 1;
    }

    std::string viewfile;
    std::string save_conv_view;
    if (parent_dir.empty())
    { // if empty, no / at start
        viewfile = "." + file_name + std::string(".flow.view");
        save_conv_view = "." + file_name + "_conv.flow.view";
    }
    else
    {
        viewfile = parent_dir + "/." + file_name + std::string(".flow.view");
        save_conv_view = parent_dir + "/." + file_name + "_conv.flow.view";
    }

    assist::core::helper::TreeElement::SPtr loaded_view = assist::xml::XmlLoader::load_document(viewfile);
    if (loaded_view)
    {
        auto conv_view = convert->convert_view(loaded_view);
        if (conv_view)
        {
            assist::xml::XmlLoader::save_document(conv_view, save_conv_view);
        }
        else
        {
            std::cerr << "Cannot save view file in " << save_conv_view << std::endl;
        }
    }
    else
    {
        std::cerr << "Cannot load view file : " << viewfile << std::endl;
    }

    return 0;
}
