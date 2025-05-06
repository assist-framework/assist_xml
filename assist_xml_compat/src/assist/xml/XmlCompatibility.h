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

    static void printAvail() {
        std::cout << "Avalaible compatibility version are " << std::endl;
        for (auto it=getFactory()->m_compat.cbegin();it!=getFactory()->m_compat.cend();it++) {
            std::cout << " - " << it->first << std::endl;
        }
    }

    static XMLCompatibility::SPtr getCompatibility(const char * n) {
        if (n == NULL) return NULL;

        auto it = getFactory()->m_compat.find(n);
        if (it == getFactory()->m_compat.cend()) return NULL;

        return it->second();
    }

    template<class T>
    static int add_compatibility(const char * version) {
        getFactory()->m_compat[version] = [](){ return XMLCompatibility::SPtr(new T()); };
        return getFactory()->m_compat.size();
    }

private:
    std::map<std::string,std::function<XMLCompatibility::SPtr()> > m_compat;

    static CompatibilityFactory * getFactory();

    CompatibilityFactory() {}
};



}
