#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseNode {


static void save(core::BaseNode * c, core::helper::TreeElement::SPtr parent) {

}

static void load(core::BaseNode * c, core::helper::TreeElement::SPtr parent) {

}

int res = XMLFactory::add<core::BaseNode>(&save,&load);

}

