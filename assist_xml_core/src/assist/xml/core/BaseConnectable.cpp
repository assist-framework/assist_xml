#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseConnectable {


static void save(core::BaseConnectable * Connectable, core::helper::TreeElement::SPtr parent) {

}

static void load(core::BaseConnectable * Connectable, core::helper::TreeElement::SPtr parent) {

}

int res = XMLFactory::add<core::BaseConnectable>(&save,&load);

}

