#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/internaldata/SaveStatus.h>

namespace assist::xml {

static bool save(core::BaseParams * c, core::helper::TreeElement::SPtr component) {
    auto s = c->internalData().get<core::SaveStatus>();
    if (s) {
        std::istringstream is;
        bool res = s->save(c,is);
        if (res) component->setAttribute(c->getName(), is.str());
        return res;
    }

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

