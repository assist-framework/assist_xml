#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/core/BaseConnectable.h>
#include <assist/xml/core/BaseDataNode.h>
#include <assist/xml/core/BaseParams.h>
#include <assist/xml/core/Context.h>
#include <assist/xml/core/InternalData.h>
#include <assist/xml/core/InternalDataContainer.h>
#include <assist/xml/core/BaseDataOut.h>
#include <assist/xml/core/BaseNode.h>

namespace assist::xml {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    XMLFactory::add<core::BaseConnectable>(&BaseConnectable::save,&BaseConnectable::load);
    XMLFactory::add<core::BaseDataOut>(&BaseDataOut::save,&BaseDataOut::load);
    XMLFactory::add<core::BaseDataNode>(&BaseDataNode::save,&BaseDataNode::load);
    XMLFactory::add<core::BaseParams>(&BaseParams::save,&BaseParams::load);
    XMLFactory::add<core::Context>(&Context::save,&Context::load);
    XMLFactory::add<core::InternalData>(&InternalData::save,&InternalData::load);
    XMLFactory::add<core::InternalDataContainer>(&InternalDataContainer::save,&InternalDataContainer::load);
    XMLFactory::add<core::BaseNode>(&BaseNode::save,&BaseNode::load);
}

}

