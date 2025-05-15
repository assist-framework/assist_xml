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

        m_link = val;
        return true;
    }

    std::string toString() {
        return std::string (" src_pin:") + m_pin->getName() + " dst_pin:" + m_link;
    }

    bool load() {
         auto n = m_link.find('.');
         if (n==m_link.npos) {
             std::string name_dst = m_link.substr(1);
             auto dst_node = core::Context::getRootContext()->getData(name_dst).lock();
             if (dst_node == NULL) return false;

             if (m_pin->canAddInput(dst_node.get())) {
                 m_pin->addInput(dst_node.get());
                 return true;
             }
         } else {
             std::string name_node_dst = m_link.substr(1,n-1);
             std::string name_pin_dst = m_link.substr(n+1);

             auto dst_node = core::Context::getRootContext()->getNode(name_node_dst).lock();
             if (dst_node == NULL) return false;

             auto c = dst_node->getConnectable(name_pin_dst);
             if (c==NULL) return false;

             if (m_pin->canAddInput(c)) {
                 m_pin->addInput(c);
                return true;
             }
         }

         return false;
    }

private:
   sofa::core::objectmodel::BaseObject * m_node;
   sofaplugin::SofaParamsWrapper::SPtr m_pin;
   std::string m_link;

};

static bool save(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += ConnectionLoading::getPath(inputs[i]);
        }
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(sofaplugin::SofaParamsWrapper * c, core::helper::TreeElement::SPtr parent) {
    return ConnectionLoading::connect_input(c,parent);
}

}
