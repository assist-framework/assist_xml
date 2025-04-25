#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/GlfwBackend.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlLoader.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>

namespace assist::xml::GlfwBackend {

//core::helper::TreeElement::SPtr m_loaded_xml;

//void loadWindowsFomXML() {
//    auto window_it = s_windows_content.begin();
//    for (auto it=m_loaded_xml->childs().cbegin();it!=m_loaded_xml->childs().cend();it++) {
//        core::helper::TreeElement::SPtr e = *it;
//        if (e->Value() != std::string("ExternalWindow")) continue; // e have already processed that

//        double freq = 25;
//        int x = -1;
//        int y = -1;
//        int w = -1;
//        int h = -1;

//        std::string name = std::string("external_window_") + std::to_string((long) this);
//        std::vector<long> ids;

//        e->getAttribute("name",name);
//        e->getAttribute("frequency",freq);
//        e->getAttribute("x",x);
//        e->getAttribute("y",y);
//        e->getAttribute("w",w);
//        e->getAttribute("h",h);
//        e->getAttribute("id",ids);

//        MainWindow * mw = NULL;
//        if (window_it != s_windows_content.cend()) {
//            mw = window_it->first;
//            window_it++;
//        }

//        //OPEN EXTERNAL WINDOW (LATER ==> custom gui cannot yet be associated))
//        assist::core::helper::Scheduler::executeLater([this,mw,freq,x,y,w,h,name,ids] {
//            MainWindow * window = mw;

//            if (window==NULL) {
//                window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(name.c_str(), freq);
//                if (window==NULL) {
//                    std::cerr << "Cannot create external glfw window" << std::endl;
//                    return;
//                }
//            } else {
//                window->setName(name);
//                window->setFrequency(freq);
//            }

//            if (x!=-1 || y!=-1) window->setPos(std::pair<int,int>(x,y));
//            if (w!=-1 || h!=-1) window->setSize(std::pair<int,int>(w,h));

//            for (unsigned i=0;i<ids.size();i++) {
//                auto c_gui = core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
//                BaseCustomGUI * gui = c_gui->getCustomGuiFromId(ids[i]);
//                if (gui) setWindow(gui,window);
//            }
//        });
//    }

//    if (! s_windows_content.empty()) {
//        //never delete first window
//        if (window_it == s_windows_content.cbegin())
//            window_it++;

//        //destroy ununsed windows
//        for(;window_it!=s_windows_content.cend();window_it++) {
//            window_it->first->close_window();
//        }
//    }
//}

void load(visual::GlfwBackend * glfw,core::helper::TreeElement::SPtr loadedInternalData) {
//    m_loaded_xml = loadedInternalData;
//    if (s_load_windows) loadWindowsFomXML();
}



void save(visual::GlfwBackend * c,core::helper::TreeElement::SPtr currXmlElem) {
    core::helper::TreeElement::SPtr glfw = core::helper::TreeElement::create("GlfwBackend");

    for (auto it = c->getAllWindows().cbegin();it!=c->getAllWindows().cend();it++) {
        visual::MainWindow* w = it->first;

        core::helper::TreeElement::SPtr component = core::helper::TreeElement::create("ExternalWindow");
        component->setAttribute("name", w->getName());
        component->setAttribute("frequency", w->getFrequency());
        component->setAttribute("x", w->getPos().first);
        component->setAttribute("y", w->getPos().second);
        component->setAttribute("w", w->getSize().first);
        component->setAttribute("h", w->getSize().second);

        auto & c_gui = it->second.custom_gui;

        std::vector<long> ids;
        for (auto itcgui=c_gui.cbegin();itcgui!=c_gui.cend();itcgui++)
            ids.push_back((*itcgui)->getId());

        component->setAttribute("id", ids);

        glfw->insertEndChild(component);
    }

    currXmlElem->insertEndChild(glfw);
}

int res = XMLFactory::add<visual::GlfwBackend>(&save,&load);

}
