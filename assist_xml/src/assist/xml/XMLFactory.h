#pragma once

#include <unordered_map>
#include <typeindex>
#include <functional>
#include <memory>
#include <iostream>
#include <assist/xml/TreeElement.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <cxxabi.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::xml {

struct XMLSaveTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[XMLSaveTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

    // Factory pour le SAVE de n’importe quel type T
    using Factory = assist::core::TreeFactory<
        struct XMLSaveTag,    // Tag unique
        bool,             // RETURN
        TreeElement*          // ARGS...
    >;

};

struct XMLLoadTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[XMLLoadTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

    // Factory pour le LOAD de n’importe quel type T
    using Factory = assist::core::TreeFactory<
        struct XMLLoadTag,    // Tag unique
        bool,             // RETURN
        TreeElement*          // ARGS...
    >;
};


struct XMLGetConnectablePathTag {
    static std::string defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
        // not found in top-level children
        std::cerr << "[XMLPathTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return "";
    }

    // Factory pour le LOAD de n’importe quel type T
    using Factory = assist::core::TreeFactory<struct XMLGetConnectablePathTag,    // Tag unique
        std::string             // RETURN
    >;
};


struct XMLGetConnectableTag{
    static core::BaseConnectable* defaultHandler(void * /*data*/, const std::type_info & runtime_type,const std::string & name) {
        std::cerr << "[GetConnectableFactory] : Cannot find BaseConnectable for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type) << " with name " << name
                  << std::endl;
        return NULL;
    }

    using Factory = assist::core::TreeFactory<XMLGetConnectableTag,
                                                core::BaseConnectable*, //return
                                                const std::string & //path params
                                               >;
};

struct XMLConnectFactoryTag{
    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type,core::BaseConnectable * c,std::stringstream  & error) {
        error << "[XMLConnectFactoryTag] : Cannot find BaseConnectable for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type) << " with name " << c->getName()
                  << std::endl;
        return false;
    }

    using Factory = assist::core::TreeFactory<XMLConnectFactoryTag,
                                                bool, //return
                                                core::BaseConnectable * , //params connect to
                                                std::stringstream  &  //error param
                                               >;
};

using XMLSaveFactory = XMLSaveTag::Factory;
using XMLLoadFactory = XMLLoadTag::Factory;

using XMLConnectFactory = XMLConnectFactoryTag::Factory;
using XMLGetConnectablePathFactory = XMLGetConnectablePathTag::Factory;
using XMLGetConnectableFactory = XMLGetConnectableTag::Factory;

}

// }
