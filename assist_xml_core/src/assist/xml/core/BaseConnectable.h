#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>

namespace assist::xml::BaseConnectable {

// virtual const std::string getPath() const = 0;


// const std::string getPath() const override {
//     return BaseConnectable::linkStr() + m_owner->getName() + "." + getName();
// }


static void save(core::BaseConnectable * c, core::helper::TreeElement::SPtr component) {
    // std::vector<core::BaseConnectable*> inputs;
    // c->getInputs(inputs);
    // if (inputs.size()) {
    //     std::string link;
    //     for (unsigned i=0;i<inputs.size();i++) {
    //         if (i>0) link+=" ";
    //         link += inputs[i]->getPath();
    //     }
    //     component->setAttribute(c->getName(),link);
    // }

    // std::vector<core::BaseConnectable*> outputs;
    // c->getOutputs(outputs);
    // if (outputs.size()) {
    //     std::string link;
    //     for (unsigned i=0;i<outputs.size();i++) {
    //         if (i>0) link+=" ";
    //         link += outputs[i]->getPath();
    //     }
    //     component->setAttribute(c->getName(),link);
    // }
    std::cerr << "CANNOT SAVE BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
}

static void load(core::BaseConnectable * c, core::helper::TreeElement::SPtr /*parent*/) {
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
}

// static void save(core::BaseDataLinkIn* c, core::helper::TreeElement::SPtr component) {

// }


}

