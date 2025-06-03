#include <assist/xml/GLMainMenu.h>
#include <assist/xml/GLMenu.h>
#include <assist/xml/GLRenderingFrame.h>
#include <assist/xml/OpenGlViewer.h>

namespace assist::xml {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
//    XMLFactory::add<gl::GLMainMenu>(&save,&load);
//    XMLFactory::add<gl::BaseMenuGL>(&save,&load);
    XMLFactory::add<gl::GLRenderingFrame>(&save,&load);
    XMLFactory::add<gl::OpenGlViewer>(&save,&load);
}

}

