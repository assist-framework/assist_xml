#pragma once

#include <string>
#include <vector>
#include <functional>
#include <assist/xml/XmlLoader.h>

namespace assist::xml {

class XMLCompatibility {
public:
    typedef std::shared_ptr<XMLCompatibility> SPtr;


    virtual core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded) = 0;

    virtual core::helper::TreeElement::SPtr convert_view(core::helper::TreeElement::SPtr loaded) = 0;

};


class CompatibilityFactory {
public:

    template<class T>
    static void create_compatibility() {
        getFactory()->m_compat = XMLCompatibility::SPtr(new T());
    }

    static core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded) {
        if (getFactory()->m_compat) return getFactory()->m_compat->convert_model(loaded);
        else return loaded;
    }

    static core::helper::TreeElement::SPtr convert_view(core::helper::TreeElement::SPtr loaded) {
        if (getFactory()->m_compat) return getFactory()->m_compat->convert_view(loaded);
        else return loaded;
    }

private:
    XMLCompatibility::SPtr m_compat;

    static CompatibilityFactory * getFactory();

    CompatibilityFactory() {}
};



}
