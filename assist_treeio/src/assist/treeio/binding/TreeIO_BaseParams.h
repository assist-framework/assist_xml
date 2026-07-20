#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/BaseData.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/treeio/SaveStatus.h>

namespace assist::treeio {

namespace TreeIO_BaseData {

    bool save(core::BaseData * c, TreeElement * component) {
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return true;

        if (SaveStatus * s = c->internalData().get<SaveStatus>()) {
            std::ostringstream is;
            if (s->save(c,is)) {
                component->addAttribute(c->getName(), is.str())->bind(c);
                return true;
            } else return false;
        }

        if (c->getNbModification() == 0) return true;
        component->addAttribute(c->getName(), value)->bind(c);

        return true;
    }

    bool load(core::BaseData * c, TreeElement * parent) {
        auto attr = parent->Attribute(c->getName());
        if (! attr) {
            std::cerr << "[TreeIO] " << parent->Value() << " has no BaseData attribute " << c->getName() << std::endl;
            return false;
        }

        std::string value = attr->get();

        if (value.size()) {
            if (value[0] == '~' && dynamic_cast<core::BaseDataOut*>(c)) {
                std::cerr << "[TreeIOLoader] The data " << c->getName() << " is not connectable. It cannot read link starting with ~" << std::endl;
                return false;
            }
        }

        //This cast is needed to use the specialization of string that read the full string until the end (not stopping at end line)
        if (auto str = dynamic_cast<core::TBaseData<std::string>*>(c)) str->setValue(value);
        else c->setValueString(value.c_str());

        c->internalData().get_or_create<SaveStatus>(value, SaveStatus::MODE_NORMAL);

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseData>(&load);
        TreeIOSaveFactory::add<core::BaseData>(&save);
    }

}

namespace TreeIO_BaseParams {

    bool save(core::BaseDataSignal * c, TreeElement * component) {
        return TreeIO_BaseData::save(c,component);
    }

    bool load(core::BaseDataSignal * c, TreeElement * parent) {
        return TreeIO_BaseData::load(c,parent);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataSignal>(&load);
        TreeIOSaveFactory::add<core::BaseDataSignal>(&save);
    }

}

}

