#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::TaskNode {


static void save(core::TaskNode * c, core::helper::TreeElement::SPtr parent) {

}

static void load(core::TaskNode * c, core::helper::TreeElement::SPtr parent) {

}

int res = XMLFactory::add<core::TaskNode>(&save,&load);

}

