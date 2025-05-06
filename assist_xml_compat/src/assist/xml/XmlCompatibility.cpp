#include <assist/xml/XmlCompatibility.h>

namespace assist::xml {

CompatibilityFactory * CompatibilityFactory::getFactory() {
    static CompatibilityFactory * s_factory = NULL;
    if (s_factory == NULL) s_factory = new CompatibilityFactory();
    return s_factory;
}



}
