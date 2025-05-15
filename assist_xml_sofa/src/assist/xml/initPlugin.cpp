#include <assist/xml/SofaRoot.h>
#include <assist/xml/SofaParamsWrapper.h>

namespace assist::xml {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

    XMLFactory::add<sofaplugin::SofaRoot>(&save,&load);
    XMLFactory::add<sofaplugin::SofaParamsWrapper>(&save,&load);

}

}
