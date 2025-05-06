#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofa/SofaNodeRefGui.h>
#include <assist/sofa/SofaRootNodeGui.h>
#include <assist/xml/BaseNodeGui.h>
#include <assist/xml/core/ParamsContainer.h>

namespace assist::xml::SofaNodeRefGui {

void save(visual::SofaNodeRefGui * gui, core::helper::TreeElement::SPtr baseNodeGui) {
    auto root = gui->getNode();
    if (!root) return;

    auto elm = core::helper::TreeElement::create("SofaNode");
    ParamsContainer::save(gui,elm);
    if (elm->attributes().size()) {
        elm->setAttribute("path",root->getPathName());
        baseNodeGui->insertEndChild(elm);
    }

    for (auto it=root->getSofaObject()->object.begin();it!=root->getSofaObject()->object.end();it++) {
        auto assist = gui->getGuiObject(*it);
        xml::XMLFactory::save(assist.get(),typeid(*assist.get()),baseNodeGui);
    }

    for (auto it=root->getSofaObject()->child.begin();it!=root->getSofaObject()->child.end();it++) {
        auto assist = gui->getGuiNode(*it);
        xml::XMLFactory::save(assist.get(),typeid(*assist.get()),baseNodeGui);
    }
}

void load(visual::SofaNodeRefGui * gui, core::helper::TreeElement::SPtr loadedInternalData) {

}

}
