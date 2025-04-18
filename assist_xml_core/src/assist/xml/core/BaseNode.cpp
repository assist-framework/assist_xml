#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>

namespace assist::xml::BaseNode {


static void save(core::BaseNode * c, core::helper::TreeElement::SPtr parent) {

}

static void load(core::BaseNode * c, core::helper::TreeElement::SPtr parent) {
    std::cout << "LOAD BASE NODE " << core::helper::NameDecoder::decodeClassName(c->getTypeInfo()) << std::endl;
}

int res = XMLFactory::add<core::BaseNode>(&save,&load);

}

