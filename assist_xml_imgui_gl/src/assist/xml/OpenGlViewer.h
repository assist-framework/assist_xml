#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/gl/GLContext.h>
#include <assist/gl/OpenGlViewer.h>
#include <assist/xml/core/ParamsContainer.h>

namespace assist::xml {

bool save(gl::OpenGlViewer * gl, TreeElement::SPtr e) {
    save((core::ParamsContainer*)gl,e);

    auto frame = TreeElement::create("GLRenderingFrame");
    xml::XMLFactory::save(gl->getFrame(),frame);
    e->insertEndChild(frame);

    return true;
}


bool load(gl::OpenGlViewer * gl, TreeElement::SPtr menu) {
    load((core::ParamsContainer*)gl,menu);

    for (unsigned i=0;i<menu->childs().size();i++) {
       auto xml = menu->childs()[i];

       if (xml->Value() == "GLRenderingFrame") {
           xml::XMLFactory::load(gl->getFrame(),xml);
       } else {
           std::cerr << "OpenGlViewer cannot load child " << xml->Value() << std::endl;
       }
    }

    return true;
}

}
