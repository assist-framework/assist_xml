#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/core/model/Context.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

class ConnectionLoading : public BaseConnectionLoading {
public:

    ConnectionLoading(core::BaseConnectable * l,const std::string & x)
    : m_link(l)
    , m_xml(x)
    {}

    bool load() override {
        std::string xml = m_xml.substr(1);
        core::BaseConnectable * c = XMLGetConnectableFactory::invoke(core::Context::getRootContext(),xml);
        if (c == NULL) {
            error << "no connectable found with path : " << m_xml;
            return false;
        }

        return XMLConnectFactory::invoke(m_link,c,error);
    }

private:
    core::BaseConnectable * m_link;
    const std::string m_xml;
};

}

