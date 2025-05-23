#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaDataWrapper.h>
#include <assist/xml/ConnectionLoading.h>
#include <sofa/simulation/SceneCheckMainRegistry.h>
#include <assist/visual/internaldata/InternalDataSaveStatus.h>

namespace assist::xml {


class SofaConnectionLoading : public BaseConnectionLoading {
public:

    typedef std::shared_ptr<SofaConnectionLoading> SPtr;

    SofaConnectionLoading(sofaplugin::BaseAssistSofaObject * node)
    : m_node(node)
    , m_pin(NULL)
    {}

    core::BaseConnectable * getConnectable(const std::string & name) {
        auto res = m_node->getConnectable(name);
        if (res == NULL) std::cerr << "Cannot find data " << name << " in " << m_node->getName() << std::endl;
        return res;

    }

    bool parse(const std::string & key,const std::string & val) {
        m_pin = getConnectable(key);

        if (m_pin == NULL) {
            std::cerr << "Node " << m_node->getName() << " (" << m_node->getClassName() << ") has no attribute "  << key << std::endl;
            return false;
        }

        m_connection_loading = ConnectionLoading::createFromLink(val);
        return m_connection_loading != NULL;
    }

    std::string toString() {
        return std::string (" src_pin:") + m_pin->getName();
    }

    bool load() {
        return xml::XMLFactory::load(m_pin,m_connection_loading);
    }

private:
   sofaplugin::BaseAssistSofaObject * m_node;
   core::BaseConnectable * m_pin;
   core::helper::TreeElement::SPtr m_connection_loading;
};

static bool save(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr component) {
    if (c->getInLinked() != NULL) return ConnectionLoading::save_input_links(c,component);

    auto save = c->internalData().get<core::SaveStatus>();
    if (save == NULL) return true;

//    if (save->mode() == 0) component->delAttribute(c->getName());
//    else if (save->mode() == 1) component->setAttribute(c->getName(),c->getValueString());
    return true;
}

static bool load(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr parent) {
    return ConnectionLoading::connect_input(c,parent);
}

}
