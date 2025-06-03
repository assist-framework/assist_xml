#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/core/BaseConnectable.h>
#include <assist/xml/core/BaseDataNode.h>
#include <assist/xml/core/BaseParams.h>
#include <assist/xml/core/Context.h>
#include <assist/xml/core/InternalData.h>
#include <assist/xml/core/InternalDataContainer.h>
#include <assist/xml/core/BaseNode.h>
#include <assist/xml/core/ParamsContainer.h>

namespace assist::xml {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    XMLFactory::add<core::BaseParams>(&save,&load);
    XMLFactory::add<core::Context>(&save,&load);
    XMLFactory::add<core::InternalData>(&save,&load);
    XMLFactory::add<core::InternalDataContainer>(&save,&load);

    XMLFactory::add<core::BaseNode>(&save,&load);
    XMLFactory::add<core::BaseDataNode>(&save,&load);

    XMLFactory::add<core::BaseConnectable>(&save,&load);
    XMLFactory::add<core::BaseDataLinkIn>(&save,&load);
    XMLFactory::add<core::BaseDataLinkOut>(&save,&load);
    XMLFactory::add<core::BaseDataLinkInOut>(&save,&load);
    XMLFactory::add<core::BaseSignalIn>(&save,&load);
    XMLFactory::add<core::BaseSignalOut>(&save,&load);
    XMLFactory::add<core::BaseDataListInput>(&save,&load);
    XMLFactory::add<core::BaseDataOut>(&save,&load);

    XMLFactory::add<core::ParamsContainer>(&save,&load);
}

}

