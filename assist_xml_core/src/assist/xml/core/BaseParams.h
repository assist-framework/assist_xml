#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

static bool save(core::BaseParams * c, core::helper::TreeElement::SPtr component) {
    if (c->getNbModification() == 0) return true;
    std::string value = c->getValueString();
    if (value == c->getDefaultValueString()) return true;

    component->setAttribute(c->getName(), value);
    return true;
}

static bool load(core::BaseParams * c, core::helper::TreeElement::SPtr parent) {
    if (! parent->Attribute(c->getName())) {
        std::cerr << "XML " << parent->Value() << " has no BaseParams attribute " << c->getName() << std::endl;
        return false;
    }

    c->setValueString(parent->Attribute(c->getName()));
    return false;
}

}

