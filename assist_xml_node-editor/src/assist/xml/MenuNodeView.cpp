#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseMenuNodeEditor {

    , m_shareLoad(NULL)
    core::helper::TreeElement::SPtr m_shareLoad;    
    
        void initFromXml(BaseMenuNodeEditor * menu) {
        if (m_shareLoad == NULL) return;

        for (auto it = m_shareLoad->childs().cbegin();it!=m_shareLoad->childs().cend();it++) {
            if ((*it)->Value() == menu->className()) {
                menu->loadFromXml(*it);
                m_shareLoad->removeChild(*it);
                return;
            }
        }
    }
    
    void loadFromXml(core::helper::TreeElement::SPtr menu) {
        m_shareLoad = menu;
        for (unsigned i=0;i<menu->childs().size();i++) {
            if (menu->childs()[i]->Value() == "MenuNodeView") {
                menu->childs()[i]->getAttribute("width",m_leftPaneWidth);
                menu->removeChild(menu->childs()[i]);
                break;
            }
        }

//        for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
//            for (unsigned j=0;j<menu->childs().size();j++) {
//                if (menu->childs()[j]->Value() == it->second->className()) {
//                    it->second->loadFromXml(menu->childs()[j]);
//                    menu->removeChild(menu->childs()[j]);
//                    break;
//                }
//            }
//        }
    }

    void saveToXml(core::helper::TreeElement::SPtr menu) {
        core::helper::TreeElement::SPtr submenu = core::helper::TreeElement::create("MenuNodeView");
        submenu->setAttribute("width",m_leftPaneWidth);
        menu->insertEndChild(submenu);

        for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
            core::helper::TreeElement::SPtr submenu = core::helper::TreeElement::create(it->second->className());

            it->second->saveToXml(menu);

            if (submenu->childs().size() || submenu->attributes().size())
                menu->insertEndChild(submenu);
        }

    }


int res = XMLFactory::add<core::BaseDataContainer>(&save,&load);

}
