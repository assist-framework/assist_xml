#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseParams {

static void save(core::BaseParams * c, core::helper::TreeElement::SPtr component) {
    if (c->getNbModification() == 0) return;
    std::string value = c->getValueString();
    if (value == c->getDefaultValueString()) return;

    component->setAttribute(c->getName(), value);
}

static void load(core::BaseParams * c, core::helper::TreeElement::SPtr parent) {
    if (! parent->Attribute(c->getName())) {
        std::cerr << "XML " << parent->Value() << " has no BaseParams attribute " << c->getName() << std::endl;
        return;
    }

    c->setValueString(parent->Attribute(c->getName()));
}

int res = XMLFactory::add<core::BaseParams>(&save,&load);

}

