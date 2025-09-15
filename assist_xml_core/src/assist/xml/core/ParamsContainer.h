#pragma once

#include <assist/core/model/links/Params.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

bool save(core::ParamsContainer * c, TreeElement::SPtr component) {
    for (auto it=c->getParams().cbegin();it!=c->getParams().cend();it++) {
        xml::XMLFactory::save(*it,component);
    }
    return true;
}

bool load(core::ParamsContainer * c, TreeElement::SPtr parent) {
    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (auto p = c->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else {
            std::cerr << core::helper::NameDecoder::decodeClassName(typeid(*c)) << " has no attribute " << it->first << std::endl;
        }
    }
    return true;
}

}

