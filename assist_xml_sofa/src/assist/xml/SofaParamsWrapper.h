#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/sofaplugin/SofaDataWrapper.h>
#include <assist/xml/ConnectionLoading.h>
#include <sofa/simulation/SceneCheckMainRegistry.h>

namespace assist::xml {


static void save(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += c->getData()->getOwner()->toBaseObject()->getContext()->getName() + "." + ConnectionLoading::getPath(inputs[i]);
        }
        component->setAttribute(c->getName(),link);
    }
}

static void load(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr /*parent*/) {
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
}

}
