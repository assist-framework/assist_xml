#include <memory>
#include <assist/core/Context.h>
#include <assist/visual/window/WindowBackend.h>
#include <assist/visual/widget/WidgetData.h>

#include <assist/visual/window/MainWindow.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::Backend {

void loadBackendFromXML(assist::visual::Backend * mw,core::helper::TreeElement::SPtr currXmlElem) {
//    XMLInternalDataLoading::SPtr loader(new XMLInternalDataLoading(currXmlElem));
//    loader->initFromXML(mw->getBackend(),typeid(*mw->getBackend()));
//    mw->setInternalDataLoading(loader);

    for (auto it=currXmlElem->childs().cbegin();it!=currXmlElem->childs().cend();it++) {
        if ((*it)->Value() == mw->getBackend()->getClassName()) {
            xml::XMLFactory::load(mw->getBackend(),typeid(*mw->getBackend()),*it);
        }
    }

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

    xml::XMLFactory::save(backend->getBackend(),currXmlElem);
}

int backend = xml::XMLFactory::add<visual::Backend>(saveToXml, loadFromXml);



// void loadWindowBackend(assist::visual::WindowBackend * mw, core::helper::TreeElement::SPtr currXmlElem) {}

// void saveWindowBackend(assist::visual::WindowBackend * backend, core::helper::TreeElement::SPtr currXmlElem) {}

// int window_backend = xml::XMLFactory::add<visual::WindowBackend>(saveWindowBackend, loadWindowBackend);

}
