#pragma once

#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

void loadFromXml(assist::visual::Backend * mw, core::helper::TreeElement::SPtr currXmlElem) {
    if (currXmlElem == NULL) return;
    loadBackendFromXML(currXmlElem);
}

void saveToXml(assist::visual::Backend * mw, core::helper::TreeElement::SPtr currXmlElem) {
    auto backend = core::helper::TreeElement::create("Backend");

    if (m_backend)
        m_backend->saveToXml(backend);

    if (! backend->childs().empty()) {
        currXmlElem->insertEndChild(backend);
    }
}


void loadBackendFromXML(core::helper::TreeElement::SPtr currXmlElem) {
    if (m_backend == NULL) return;

    for (unsigned i=0;i<currXmlElem->childs().size();i++) {
        if (currXmlElem->childs()[i]->Value() == m_backend->getClassName()) {
            m_backend->loadFromXml(currXmlElem->childs()[i]);
            currXmlElem->removeChild(currXmlElem->childs()[i]);
            return;
        }
    }
}


int backend = xml::XMLFactory::add<Backend>(saveToXml, loadFromXml);


}
