#pragma once

#include <assist/core/model/InternalData.h>
#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlLoader.h>


namespace assist::xml {

bool load(core::InternalData * id, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto it=currXmlElem->attributes().cbegin(); it!=currXmlElem->attributes().cend(); it++) {
        id->setParam(it->first, it->second);
    }
    return true;
}

bool save(core::InternalData * id, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto itdp = id->getParams().cbegin(); itdp != id->getParams().cend(); itdp++)
        currXmlElem->setAttribute((*itdp)->getName(), (*itdp)->getValueString());
    return true;
}

}
