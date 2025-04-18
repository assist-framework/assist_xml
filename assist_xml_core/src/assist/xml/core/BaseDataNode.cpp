#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseDataNode {

static void save(core::BaseDataNode * c, core::helper::TreeElement::SPtr component) {
    if (c->getNbModification() == 0) return;
    std::string value = c->getValueString();
    if (value == c->getDefaultValueString()) return;

    component->setAttribute(c->getName(), value);
}

static void load(core::BaseDataNode * c, core::helper::TreeElement::SPtr parent) {
    std::cout << "LOAD DATA " << core::helper::NameDecoder::decodeFullName(c->getDataTypeInfo()) << std::endl;
}

int res = XMLFactory::add<core::BaseDataNode>(&save,&load);

}

