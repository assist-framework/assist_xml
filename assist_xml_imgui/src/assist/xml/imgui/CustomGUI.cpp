#include <assist/core/helper/NameDecoder.h>
#include <assist/visual/Utils.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/visual/window/MainWindow.h>
#include <assist/core/model/InternalData.h>
#include <assist/visual/Utils.h>
#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/xml/XmlLoader.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::CustomGui {


void load(visual::CustomGui* cg, core::helper::TreeElement::SPtr e) {
    cg->clear_custom_gui();

    for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
        cg->createCustomGUI((*it)->Value(),(*it)->attributes());
    }
}

void save(visual::CustomGui * gui, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto itd=gui->getParams().cbegin();itd!=gui->getParams().cend();itd++) {
        auto d = (*itd);
        currXmlElem->setAttribute(d->getName(), d->getValueString());
    }

    for (auto it=gui->getCustomGui().cbegin();it!=gui->getCustomGui().cend();it++) {
        core::helper::TreeElement::SPtr gui = core::helper::TreeElement::create((*it)->getClassName());
        xml::XMLFactory::getRoot()->save((*it).get(),typeid(*(*it).get()),gui);
        currXmlElem->insertEndChild(gui);
    }
}

int customgui = xml::XMLFactory::add<visual::CustomGui>(save, load);


}
