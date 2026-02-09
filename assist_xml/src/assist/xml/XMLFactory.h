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

};

struct XMLLoadTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[XMLLoadTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

};

// Factory pour le SAVE de n’importe quel type T
using XMLSaveFactory = assist::core::TreeFactory<
    struct XMLSaveTag,    // Tag unique
    bool,             // RETURN
    TreeElement*          // ARGS...
>;

// Factory pour le LOAD de n’importe quel type T
using XMLLoadFactory = assist::core::TreeFactory<
    struct XMLLoadTag,    // Tag unique
    bool,             // RETURN
    TreeElement*          // ARGS...
>;

}

// }
