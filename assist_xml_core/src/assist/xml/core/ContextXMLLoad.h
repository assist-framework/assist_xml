#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

class ContextXMLLoad : public core::InternalData, public core::Context::ContextModificationCallback {
public:

    ContextXMLLoad(TreeElement::SPtr l)
        : m_loaded(l) {}

    void node_created(core::BaseNode::SPtr obj) {

    }

    void node_delete(core::BaseNode::SPtr ) {}

private:
    TreeElement::SPtr m_loaded;
};

static bool save(ContextXMLLoad * c, TreeElement::SPtr root) {



    return true;
}

static bool load(ContextXMLLoad * c, TreeElement::SPtr rootElement) {

    return true;
}

}


