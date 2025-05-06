#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseDataOut {

static void save(core::BaseDataOut * /*c*/, core::helper::TreeElement::SPtr /*component*/) {

}

static void load(core::BaseDataOut * c, core::helper::TreeElement::SPtr parent) {
    if (! parent->Attribute(c->getName())) {
        std::cerr << "XML has no BaseDataOut attribute " << c->getName() << std::endl;
        return;
    }

    c->setValueString(parent->Attribute(c->getName()));
}


}
