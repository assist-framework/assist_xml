#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/xml/ConnectionLoading.h>
#include <assist/xml/core/BaseParams.h>

namespace assist::xml {

static bool save(core::BaseConnectable * c, TreeElement::SPtr /*component*/) {
    std::cerr << "CANNOT SAVE BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool load(core::BaseConnectable * c, TreeElement::SPtr /*parent*/) {
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool save(core::BaseDataLinkIn* c, TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseDataLinkIn* c, TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
}

static bool save(core::BaseDataLinkOut* c, TreeElement::SPtr component) {
    return ConnectionLoading::save_output_links(c,component);
}

static bool load(core::BaseDataLinkOut* c, TreeElement::SPtr component) {
    return ConnectionLoading::connect_output(c,component);
}

static bool save(core::BaseSignalIn* c, TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseSignalIn* c, TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
}


static bool save(core::BaseDataLinkInOut* c, TreeElement::SPtr component) {
    if (c->hasInput()) return ConnectionLoading::save_input_links(c,component);
    else return save((core::BaseParams*)c,component);
}

static bool load(core::BaseDataLinkInOut* c, TreeElement::SPtr component) {
    if (ConnectionLoading::connect_input(c,component)) return true;

    return load((core::BaseParams*)c,component);
}

static bool save(core::BaseSignalOut* c, TreeElement::SPtr component) {
    return ConnectionLoading::save_output_links(c,component);
}

static bool load(core::BaseSignalOut* c, TreeElement::SPtr component) {
    return ConnectionLoading::connect_output(c,component);
}

static bool save(core::BaseDataListInput* c, TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(core::BaseDataListInput* c, TreeElement::SPtr component) {
    return ConnectionLoading::connect_input(c,component);
}

static bool save(core::BaseDataOut * c, TreeElement::SPtr /*component*/) {
//    return load((core::BaseParams*)c,component);
    return true;
}

static bool load(core::BaseDataOut * c, TreeElement::SPtr component) {
    return load((core::BaseParams*)c,component);
}


}

