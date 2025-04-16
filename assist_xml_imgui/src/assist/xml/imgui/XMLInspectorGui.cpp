#include <assist/xml/imgui/XMLInspectorGui.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::xml::imgui {

int XMLInspectorGuiInt = visual::CustomGUIFactory::RegisterClass()
.add<XMLInspectorGui>("Widget");

}
