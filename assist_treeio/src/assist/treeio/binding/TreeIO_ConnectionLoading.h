#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/core/model/Context.h>
#include <assist/treeio/binding/TreeIO_Container.h>

namespace assist::treeio {

class ConnectionLoading : public BaseConnectionLoading {
public:

    ConnectionLoading(core::BaseConnectable * l,core::ContainerContext * c,const std::string & x)
    : m_link(l)
    , m_path(x)
    , m_ctx(c)
    {}

    bool load() override {
        std::string path = m_path.substr(1);
        core::BaseConnectable * c = TreeIOGetConnectableFactory::invoke(core::Context::getRootContext(),path);
        if (c != NULL) return TreeIOConnectFactory::invoke(m_link,c,error);

        c = TreeIOGetConnectableFactory::invoke(m_ctx,path);
        if (c != NULL) return TreeIOConnectFactory::invoke(m_link,c,error);

        if (std::string(m_ctx->getName()).empty()) error << "no connectable found with path : " << path << " from root context";
        else error << "no connectable found with path : " << path << " from context " << m_ctx->getName();

        auto owner = m_link->getConnectableOwner();
        const auto & ownertype = typeid(*owner);
        error << " (owner:" << m_link->getConnectableOwner()->getName() << ", " << core::helper::NameDecoder::decodeFullName(ownertype) <<  ")";

        return false;
    }

private:
    core::BaseConnectable * m_link;
    const std::string m_path;
    core::ContainerContext * m_ctx;
};

}

