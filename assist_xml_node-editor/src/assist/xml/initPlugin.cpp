#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/drawing/BaseNodeGui.h>
#include <assist/xml/BaseNodeGui.h>
#include <assist/xml/NodeEditor.h>
#include <assist/xml/NodeView.h>

namespace assist::xml {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    XMLFactory::add<visual::BaseNodeGui>(&BaseNodeGui::save,&BaseNodeGui::load);

    XMLFactory::add<visual::NodeEditor>(&NodeEditor::save,&NodeEditor::load);

    XMLFactory::add<visual::NodeView>(&NodeView::save,&NodeView::load);

}

}
