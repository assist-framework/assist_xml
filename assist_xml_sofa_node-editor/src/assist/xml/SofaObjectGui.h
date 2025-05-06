#pragma once
#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofa/SofaNodeRefGui.h>
#include <assist/sofa/SofaObjectRefGui.h>
#include <assist/xml/BaseNodeGui.h>
#include <assist/xml/core/ParamsContainer.h>

namespace assist::xml::SofaObjectRefGui {

void save(visual::SofaObjectRefGui * gui, core::helper::TreeElement::SPtr baseNodeGui) {
    auto object = gui->getNode();
    if (!object) return;

    auto elm = core::helper::TreeElement::create("SofaObject");
//    ParamsContainer::save(gui,elm);
    elm->setAttribute("path",object->getPathName());

    baseNodeGui->insertEndChild(elm);
}

void load(visual::SofaObjectRefGui * gui, core::helper::TreeElement::SPtr loadedInternalData) {

}

}
