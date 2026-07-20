#pragma once

#include <iostream>
#include <assist/treeio/TreeElement.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <cxxabi.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::treeio {

struct TreeIOSaveTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[TreeIOSaveTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

    // Factory pour le SAVE de n’importe quel type T
    using Factory = assist::core::TreeFactory<
        struct TreeIOSaveTag,    // Tag unique
        bool,             // RETURN
        TreeElement*          // ARGS...
    >;

};

struct TreeIOLoadTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[TreeIOLoadTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

    // Factory pour le LOAD de n’importe quel type T
    using Factory = assist::core::TreeFactory<
        struct TreeIOLoadTag,    // Tag unique
        bool,             // RETURN
        TreeElement*          // ARGS...
    >;
};


struct TreeIOGetConnectablePathTag {
    static std::string defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
        // not found in top-level children
        std::cerr << "[TreeIOPathTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return "";
    }

    // Factory pour le LOAD de n’importe quel type T
    using Factory = assist::core::TreeFactory<struct TreeIOGetConnectablePathTag,    // Tag unique
        std::string             // RETURN
    >;
};


struct TreeIOGetConnectableTag{
    static core::BaseConnectable* defaultHandler(void * /*data*/, const std::type_info & runtime_type,const std::string & name) {
        std::cerr << "[GetConnectableFactory] : Cannot find BaseConnectable for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type) << " with name " << name
                  << std::endl;
        return NULL;
    }

    using Factory = assist::core::TreeFactory<TreeIOGetConnectableTag,
                                                core::BaseConnectable*, //return
                                                const std::string & //path params
                                               >;
};

struct TreeIOConnectFactoryTag{
    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type,core::BaseConnectable * c,std::stringstream  & error) {
        error << "[TreeIOConnectFactoryTag] : Cannot find BaseConnectable for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type) << " with name " << c->getName()
                  << std::endl;
        return false;
    }

    using Factory = assist::core::TreeFactory<TreeIOConnectFactoryTag,
                                                bool, //return
                                                core::BaseConnectable * , //params connect to
                                                std::stringstream  &  //error param
                                               >;
};

using TreeIOSaveFactory = TreeIOSaveTag::Factory;
using TreeIOLoadFactory = TreeIOLoadTag::Factory;

using TreeIOConnectFactory = TreeIOConnectFactoryTag::Factory;
using TreeIOGetConnectablePathFactory = TreeIOGetConnectablePathTag::Factory;
using TreeIOGetConnectableFactory = TreeIOGetConnectableTag::Factory;

}

// }
