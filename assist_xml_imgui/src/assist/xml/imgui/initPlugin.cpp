#include <assist/xml/XMLFactory.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::xml::imgui {

class FileOpenXML : public visual::MenuBarItem {
public:

    FileOpenXML()
    : visual::MenuBarItem("Open Xml") {}

    void update() override {
        m_openFileDialog.Display();

        if(m_openFileDialog.HasSelected()) {
            assist::core::helper::TreeElement::SPtr loaded = assist::xml::XmlLoader::load_document(m_openFileDialog.GetSelected().string());
            if (! loaded) {
                std::cerr << "Cannot read flow file : " << m_openFileDialog.GetSelected().string() << std::endl;
                return;
            }

            bool success = assist::xml::XMLFactory::getRoot()->load(assist::core::Context::getRootContext(),
                                                                    typeid(assist::core::Context),
                                                                    loaded);

            if (success)
                assist::core::helper::FileRepository::setScenePath(m_openFileDialog.GetSelected().string());

            m_openFileDialog.ClearSelected();
            m_openFileDialog.Close();
        }
    }

    void select() override {
        m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
        m_openFileDialog.SetTitle("Open assist file");
        m_openFileDialog.SetTypeFilters({ ".flow" });
        if(!m_openFileDialog.IsOpened())
            m_openFileDialog.Open();
    }


private:
    ImGui::FileBrowser m_openFileDialog;
};


class FileSaveXML : public visual::MenuBarItem {
public:
    FileSaveXML()
    : visual::MenuBarItem("Save Xml") {}

    void select() override {
        assist::core::helper::TreeElement::SPtr root = assist::core::helper::TreeElement::create("Factory");//first level (i.e. Factory) will be ignored when save document
        bool saved = assist::xml::XMLFactory::getRoot()->save(assist::core::Context::getRootContext(),
                                                                                                 typeid(assist::core::Context),
                                                                                                 root);

        if (! saved) {
            std::cerr << "Cannot save Context" << std::endl;
            return;
        }

        std::string scene = assist::core::helper::FileRepository::getScenePath();
        bool success = assist::xml::XmlLoader::save_document(root,scene);

        if (!success) {
            std::cerr << "Cannot save file " << scene << std::endl;
            return;
        }

        std::cout << scene << " saved" << std::endl;
    }
};

class FileSaveAsXML : public visual::MenuBarItem {
public:
    FileSaveAsXML()
    : visual::MenuBarItem("Save As Xml")
    , m_saveAsFileDialog(ImGuiFileBrowserFlags_EnterNewFilename|ImGuiFileBrowserFlags_CloseOnEsc|ImGuiFileBrowserFlags_CreateNewDir){}

    void update() override {
        m_saveAsFileDialog.Display();

        if (m_saveAsFileDialog.HasSelected()) {
            assist::core::helper::TreeElement::SPtr root = assist::core::helper::TreeElement::create("Factory");//first level (i.e. Factory) will be ignored when save document
            bool saved = assist::xml::XMLFactory::getRoot()->save(assist::core::Context::getRootContext(),
                                                                  typeid(assist::core::Context),
                                                                  root);

            if (! saved) {
                std::cerr << "Cannot save Context" << std::endl;
                return;
            }

            std::string scene = m_saveAsFileDialog.GetSelected().string();
            bool success = assist::xml::XmlLoader::save_document(root,scene);

            if (!success) {
                std::cerr << "Cannot save file " << scene << std::endl;
                return;
            }

            m_saveAsFileDialog.ClearSelected();
            m_saveAsFileDialog.Close();
        }
    }

    void select() override {
        m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());

        m_saveAsFileDialog.SetTitle("Save assist file");
        m_saveAsFileDialog.SetTypeFilters({ ".flow" });
        if(!m_saveAsFileDialog.IsOpened())
            m_saveAsFileDialog.Open();

    }

private:
    ImGui::FileBrowser m_saveAsFileDialog;
};

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

    visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileOpenXML()));
    visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSaveXML()));
    visual::MenuBar::getMenu().childMenu("File")->addItem(visual::MenuBarItem::SPtr(new FileSaveAsXML()));

    auto & shortcut = visual::MenuBar::getShortCut();

    shortcut[ImGuiKey_S] = []() {
        assist::core::helper::TreeElement::SPtr root = assist::core::helper::TreeElement::create("Factory");//first level (i.e. Factory) will be ignored when save document
        bool saved = assist::xml::XMLFactory::getRoot()->save(assist::core::Context::getRootContext(),
                                                              typeid(assist::core::Context),
                                                              root);

        if (! saved) {
            std::cerr << "Cannot save Context" << std::endl;
            return;
        }

        std::string scene = assist::core::helper::FileRepository::getScenePath();
        bool success = assist::xml::XmlLoader::save_document(root,scene);

        if (!success) {
            std::cerr << "Cannot save file " << scene << std::endl;
            return;
        }

        std::cout << scene << " saved" << std::endl;
    };
}

}
