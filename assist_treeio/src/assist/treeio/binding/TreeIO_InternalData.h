#pragma once

#include <assist/core/model/InternalData.h>
#include <assist/core/model/BaseData.h>
#include <assist/treeio/TreeIOFactory.h>

namespace assist::treeio {

namespace TreeIO_InternalData {

    bool load(core::InternalData * id, TreeElement * elmt) {
        for (auto attr : elmt->attributes()) {
            if (auto p = id->getParam(attr->Value())) {
                p->setValueString(attr->get().c_str());
                elmt->bind(p);
            }
        }
        return true;
    }

    bool save(core::InternalData * id, TreeElement * elmt) {
        for (auto p : id->getParams()) {
            elmt->addAttribute(p->getName(), p->getValueString());
            elmt->bind(p);
        }

        return true;
    }


    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::InternalData>(&load);
        TreeIOSaveFactory::add<core::InternalData>(&save);
    ;

    }

}

}
