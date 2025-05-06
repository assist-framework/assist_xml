#pragma once

#include <assist/core/model/BaseParams.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::ParamsContainer {

static void save(core::ParamsContainer * c, core::helper::TreeElement::SPtr component) {
    for (auto it=c->getParams().cbegin();it!=c->getParams().cend();it++) {
        xml::XMLFactory::save(*it,component);
    }
}

static void load(core::ParamsContainer * c, core::helper::TreeElement::SPtr parent) {
    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (auto p = c->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else {
            std::cerr << core::helper::NameDecoder::decodeClassName(typeid(*c)) << " has no attribute " << it->first << std::endl;
        }
    }
}

}

