#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

static bool save(core::BaseConnectable * c, core::helper::TreeElement::SPtr /*component*/) {
    std::cerr << "CANNOT SAVE BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool load(core::BaseConnectable * c, core::helper::TreeElement::SPtr /*parent*/) {
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool save(core::BaseDataLinkIn* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseDataLinkIn* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
}

static bool save(core::BaseDataLinkOut* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_output_links(c,component);
}

static bool load(core::BaseDataLinkOut* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::connect_output(c,component);
}

static bool save(core::BaseSignalIn* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseSignalIn* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
}


static bool save(core::BaseDataLinkInOut* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseDataLinkInOut* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
}

static bool save(core::BaseSignalOut* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_output_links(c,component);
}

static bool load(core::BaseSignalOut* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::connect_output(c,component);
}

static bool save(core::BaseDataListInput* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseDataListInput* c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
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

