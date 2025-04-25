#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::Backend {

void loadBackendFromXML(assist::visual::Backend * mw,core::helper::TreeElement::SPtr currXmlElem) {
//    if (mw == NULL) return;

//    for (unsigned i=0;i<currXmlElem->childs().size();i++) {
//        if (currXmlElem->childs()[i]->Value() == m_backend->getClassName()) {
//            m_backend->loadFromXml(currXmlElem->childs()[i]);
//            currXmlElem->removeChild(currXmlElem->childs()[i]);
//            return;
//        }
//    }
}

void loadFromXml(assist::visual::Backend * mw, core::helper::TreeElement::SPtr currXmlElem) {
    if (currXmlElem == NULL) return;
    loadBackendFromXML(mw,currXmlElem);
}

void saveToXml(assist::visual::Backend * backend, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto itd=backend->getParams().cbegin();itd!=backend->getParams().cend();itd++) {
        auto d = (*itd);
        currXmlElem->setAttribute(d->getName(), d->getValueString());
    }

    xml::XMLFactory::getRoot()->save(backend->getBackend(),typeid(*backend->getBackend()),currXmlElem);
}

int backend = xml::XMLFactory::add<visual::Backend>(saveToXml, loadFromXml);

}
