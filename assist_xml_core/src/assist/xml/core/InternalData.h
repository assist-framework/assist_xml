#pragma once

#include <assist/core/model/InternalData.h>
#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlLoader.h>


namespace assist::xml {

namespace XML_InternalData {
    bool load(core::InternalData * id, TreeElement * currXmlElem) {
        for (auto attr : currXmlElem->attributes()) {
            if (auto p = id->getParam(attr->Value())) {
                p->setValueString(attr->get().c_str());
                currXmlElem->bind(p);
            }
        }
        return true;
    }

    bool save(core::InternalData * id, TreeElement * currXmlElem) {
        for (auto itdp = id->getParams().cbegin(); itdp != id->getParams().cend(); itdp++) {
            currXmlElem->addAttribute((*itdp)->getName(), (*itdp)->getValueString());
            currXmlElem->bind(*itdp);
        }

        return true;
    }


    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::InternalData>(&load);
        XMLSaveFactory::add<core::InternalData>(&save);
    ;

    }

}

}
