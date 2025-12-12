#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/SaveStatus.h>

namespace assist::xml {

namespace XML_BaseData {

    bool save(core::BaseData * c, TreeElement * component) {
        if (SaveStatus * s = c->internalData().get<SaveStatus>().get()) {
            if (s->getMode() == SaveStatus::MODE_XML_LOADED) {
                std::ostringstream is;
                bool res = s->save(c,is);
                if (res) component->setAttribute(c->getName(), is.str());
                return true;
            }
        }

        if (c->getNbModification() == 0) return true;
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return true;

        component->setAttribute(c->getName(), value);

        return true;
    }

    bool load(core::BaseData * c, TreeElement * parent) {
        if (! parent->Attribute(c->getName())) {
            std::cerr << "XML " << parent->Value() << " has no BaseData attribute " << c->getName() << std::endl;
            return false;
        }

        std::string value = parent->Attribute(c->getName());
        c->internalData().get_or_create<SaveStatus>()->set_xml(value, SaveStatus::MODE_NORMAL);
        c->setValueString(value.c_str());
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseData>(&load);
        XMLSaveFactory::add<core::BaseData>(&save);
    }

}

namespace XML_BaseParams {

    bool save(core::BaseParams * c, TreeElement * component) {
        return XML_BaseData::save(c,component);
    }

    bool load(core::BaseParams * c, TreeElement * parent) {
        return XML_BaseData::load(c,parent);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseParams>(&load);
        XMLSaveFactory::add<core::BaseParams>(&save);
    }

}

}

