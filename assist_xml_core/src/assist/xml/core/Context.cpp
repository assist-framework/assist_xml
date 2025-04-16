#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::Context {


static void save(core::Context * c, TreeElement::SPtr parent) {

}

static void load(core::Context * c, TreeElement::SPtr parent) {

}

int res = XMLFactory::add<core::Context>(&save,&load);

}

