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

    ConnectionLoading(core::BaseConnectable * l,core::ContainerContext * c,const std::string & x)
    : m_link(l)
    , m_xml(x)
    , m_ctx(c)
    {}

    bool load() override {
        std::string xml = m_xml.substr(1);
        core::BaseConnectable * c = XMLGetConnectableFactory::invoke(core::Context::getRootContext(),xml);
        if (c != NULL) return XMLConnectFactory::invoke(m_link,c,error);

        c = XMLGetConnectableFactory::invoke(m_ctx,xml);
        if (c != NULL) return XMLConnectFactory::invoke(m_link,c,error);

        if (std::string(m_ctx->getName()).empty()) error << "no connectable found with path : " << xml << " from root context";
        else error << "no connectable found with path : " << xml << " from context " << m_ctx->getName();


        auto owner = m_link->getConnectableOwner();
        const auto & ownertype = typeid(*owner);
        error << " (owner:" << m_link->getConnectableOwner()->getName() << ", " << core::helper::NameDecoder::decodeFullName(ownertype) <<  ")";

        return false;
    }

private:
    core::BaseConnectable * m_link;
    const std::string m_xml;
    core::ContainerContext * m_ctx;
};

}

