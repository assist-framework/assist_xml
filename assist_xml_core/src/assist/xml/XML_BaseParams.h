#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/SaveStatus.h>

namespace assist::xml {

namespace XML_BaseData {

    bool save(core::BaseData * c, TreeElement * component) {
        if (SaveStatus * s = c->internalData().get<SaveStatus>().get()) {
            std::ostringstream is;
            if (s->save(c,is)) {
                component->addAttribute(c->getName(), is.str())->bind(c);
                return true;
            } else return false;
        }

        if (c->getNbModification() == 0) return true;
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return true;

        component->addAttribute(c->getName(), value)->bind(c);

        return true;
    }

    bool load(core::BaseData * c, TreeElement * parent) {
        auto attr = parent->Attribute(c->getName());
        if (! attr) {
            std::cerr << "XML " << parent->Value() << " has no BaseData attribute " << c->getName() << std::endl;
            return false;
        }

        std::string value = attr->get();
        c->internalData().get_or_create<SaveStatus>()->set_xml(value, SaveStatus::MODE_NORMAL);
        c->setValueString(value.c_str());
        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseData>(&load);
        XMLSaveFactory::add<core::BaseData>(&save);
    }

}

namespace XML_BaseParams {

    bool save(core::BaseDataSignal * c, TreeElement * component) {
        return XML_BaseData::save(c,component);
    }

    bool load(core::BaseDataSignal * c, TreeElement * parent) {
        return XML_BaseData::load(c,parent);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataSignal>(&load);
        XMLSaveFactory::add<core::BaseDataSignal>(&save);
    }

}

}

