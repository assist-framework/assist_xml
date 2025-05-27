#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLMenu.h>

namespace assist::xml {

//    core::helper::TreeElement::SPtr m_shareLoad;


//    void initFromXml(BaseMenuGL * menu) {
//        if (m_shareLoad == NULL) return;

//        for (auto it = m_shareLoad->childs().cbegin();it!=m_shareLoad->childs().cend();it++) {
//            if ((*it)->Value() == menu->className()) {
////                for (auto ita=(*it)->attributes().cbegin(); ita!=(*it)->attributes().cend(); ita++) {
////                    menu->setAttribute(ita->first, ita->second);
////                }

//                menu->loadFromXml(*it);

//                m_shareLoad->removeChild(*it);
//                return;
//            }
//        }
//    }

static bool load(gl::BaseMenuGL * menu, TreeElement::SPtr parent) {
//    m_shareLoad = menu;
////        for (auto itm=m_menu.cbegin();itm!=m_menu.cend();itm++) {
////            initFromXml(itm->second.get());
////        }
//    for (unsigned i=0;i<menu->childs().size();i++) {
//        if (menu->childs()[i]->Value() == "GLMenu") {
//            menu->childs()[i]->getAttribute("width",m_menuWidth);
//            menu->removeChild(menu->childs()[i]);
//            break;
//        }
//    }

    return true;
}

static bool save(gl::BaseMenuGL * menu, TreeElement::SPtr parent) {
////        for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
////            core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(it->second->getClassName());

////            for (auto itd=it->second->getParams().cbegin();itd!=it->second->getParams().cend();itd++) {
////                auto d = (*itd);
////                component->setAttribute(d->getName(), d->getValueString());
////            }

////            it->second->saveToXml(component);

////            if (component->childs().size() || component->attributes().size())
////                currXmlElem->insertEndChild(component);
////        }

//    core::helper::TreeElement::SPtr submenu = core::helper::TreeElement::create("GLMenu");
//    submenu->setAttribute("width",m_menuWidth);
//    menu->insertEndChild(submenu);

//    for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
//        core::helper::TreeElement::SPtr submenu = core::helper::TreeElement::create(it->second->className());

//        it->second->saveToXml(menu);

//        if (submenu->childs().size() || submenu->attributes().size())
//            menu->insertEndChild(submenu);
//    }

    return true;
}


//int res = XMLFactory::add<core::BaseMenuGL>(&save,&load);

}
