#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

// virtual const std::string getPath() const = 0;


// const std::string getPath() const override {
//     return BaseConnectable::linkStr() + m_owner->getName() + "." + getName();
// }


static bool save(core::BaseConnectable * c, core::helper::TreeElement::SPtr /*component*/) {
    std::cerr << "CANNOT SAVE BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool load(core::BaseConnectable * c, core::helper::TreeElement::SPtr /*parent*/) {
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool save(core::BaseDataLinkIn* c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += ConnectionLoading::getPath(inputs[i]);
        }
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseDataLinkIn* c, core::helper::TreeElement::SPtr component) {
//    ConnectionLoading::getConnectableFromPath()
    std::cerr << "CANNOT LOAD" << std::endl;
    return false;
}

static bool save(core::BaseDataLinkOut* c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> output;
    c->getOutputs(output);
    if (output.size()) {
        std::string link;
        for (unsigned i=0;i<output.size();i++) {
            if (i>0) link+=" ";
            link += ConnectionLoading::getPath(output[i]);
        }
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseDataLinkOut* c, core::helper::TreeElement::SPtr component) {
//    ConnectionLoading::getConnectableFromPath()
    std::cerr << "CANNOT LOAD" << std::endl;
    return false;
}

static bool save(core::BaseSignalIn* c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += ConnectionLoading::getPath(inputs[i]);
        }
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseSignalIn* c, core::helper::TreeElement::SPtr component) {
//    ConnectionLoading::getConnectableFromPath()
    std::cerr << "CANNOT LOAD" << std::endl;
    return false;
}


static bool save(core::BaseDataLinkInOut* c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += ConnectionLoading::getPath(inputs[i]);
        }
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseDataLinkInOut* c, core::helper::TreeElement::SPtr component) {
//    ConnectionLoading::getConnectableFromPath()
    std::cerr << "CANNOT LOAD" << std::endl;
    return false;
}

static bool save(core::BaseSignalOut* c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += ConnectionLoading::getPath(inputs[i]);
        }
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseSignalOut* c, core::helper::TreeElement::SPtr component) {
//    ConnectionLoading::getConnectableFromPath()
    std::cerr << "CANNOT LOAD" << std::endl;
    return false;
}




static bool save(core::BaseDataOut * /*c*/, core::helper::TreeElement::SPtr /*component*/) {
    return true;
}

static bool load(core::BaseDataOut * c, core::helper::TreeElement::SPtr parent) {
    if (! parent->Attribute(c->getName())) {
        std::cerr << "XML has no BaseDataOut attribute " << c->getName() << std::endl;
        return false;
    }

    c->setValueString(parent->Attribute(c->getName()));
    return true;
}


}

