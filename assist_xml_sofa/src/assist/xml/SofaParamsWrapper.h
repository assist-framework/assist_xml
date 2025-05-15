#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/sofaplugin/SofaDataWrapper.h>
#include <assist/xml/ConnectionLoading.h>
#include <sofa/simulation/SceneCheckMainRegistry.h>

namespace assist::xml {


class SofaConnectionLoading : public BaseConnectionLoading {
public:

    typedef std::shared_ptr<SofaConnectionLoading> SPtr;

    SofaConnectionLoading(sofa::core::objectmodel::BaseObject * node)
    : m_node(node)
    , m_pin(NULL)
    {}

    sofaplugin::SofaParamsWrapper::SPtr getData(const std::string & name) {
        auto it = m_node->getDataAliases().find(name);
        if (it == m_node->getDataAliases().cend()) {
            std::cerr << "Cannot find data " << name << " in " << m_node->getName() << std::endl;
            return NULL;
        }

        auto assistObject = sofaplugin::BaseAssistSofaObject::toAssist(m_node);
        if (!assistObject) {
            std::cerr << "Cannot create assist-sofa object " << std::endl;
            return NULL;
        }

        return assistObject->export_wrapper(it->second);
    }

    bool parse(const std::string & key,const std::string & val) {
        m_pin = getData(key);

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
        return xml::XMLFactory::load(m_pin.get(),m_connection_loading);
    }

private:
   sofa::core::objectmodel::BaseObject * m_node;
   sofaplugin::SofaParamsWrapper::SPtr m_pin;
   core::helper::TreeElement::SPtr m_connection_loading;
};

static bool save(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr component) {
    return ConnectionLoading::save_input_links(c,component);
}

static bool load(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr parent) {
    return ConnectionLoading::connect_input(c,parent);
}

}
