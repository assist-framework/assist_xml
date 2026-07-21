#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/BaseData.h>
#include <assist/ast/AstFactory.h>
#include <assist/ast/AstSaveStatus.h>

namespace assist::ast {

namespace AST_BaseData {

    bool save(core::BaseData * c, AstElement * elmt) {
        AstParamContainer * pc = elmt->as<AstParamContainer>();
        if (!pc) return false;

        if (AstSaveStatus * s = c->internalData().get<AstSaveStatus>()) {
            pc->addAttribute(c->getName(), s->getAttribute(c))->bind(c);
        } else {
            std::string value = c->getValueString();
            if (value == c->getDefaultValueString()) return true;
            if (c->getNbModification() == 0) return true;

            auto attr = AstAttribute::create();
            attr->setValue(value);
            pc->addAttribute(c->getName(), attr)->bind(c);
        }

        return true;
    }

    bool load(core::BaseData * c, AstElement * elmt) {
        AstParamContainer * pc = elmt->as<AstParamContainer>();
        if (!pc) return false;

        auto attr = pc->getAttribute(c->getName());
        if (! attr) {
            std::cerr << "[AST] " << pc->getClassName() << " has no BaseData attribute " << c->getName() << std::endl;
            return false;
        }

        std::string value = attr->getValue();
        if (attr->isConnected() && dynamic_cast<core::BaseDataOut*>(c)) {
            std::cerr << "[TreeIOLoader] The data " << c->getName() << " is not connectable. It cannot read link starting with ~" << std::endl;
            return false;
        }

        //This cast is needed to use the specialization of string that read the full string until the end (not stopping at end line)
        if (auto str = dynamic_cast<core::TBaseData<std::string>*>(c)) str->setValue(value);
        else c->setValueString(value.c_str());

        c->internalData().get_or_create<AstSaveStatus>(value, AstSaveStatus::MODE_NORMAL);

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstLoadFactory::add<core::BaseData>(&load);
        AstSaveFactory::add<core::BaseData>(&save);
    }

}

namespace AST_BaseParams {

    bool save(core::BaseDataSignal * c, AstElement * component) {
        return AST_BaseData::save(c,component);
    }

    bool load(core::BaseDataSignal * c, AstElement * parent) {
        return AST_BaseData::load(c,parent);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        AstLoadFactory::add<core::BaseDataSignal>(&load);
        AstSaveFactory::add<core::BaseDataSignal>(&save);
    }

}

}

