#include <assist/core/model/InternalData.h>
#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlLoader.h>


namespace assist::core {

void loadFromXml(core::InternalDataContainer::InternalData * id, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto it=currXmlElem->attributes().cbegin(); it!=currXmlElem->attributes().cend(); it++) {
        id->setAttribute(it->first, it->second);
    }
}

void saveToXml(core::InternalDataContainer::InternalData * id, core::helper::TreeElement::SPtr currXmlElem) {
    helper::TreeElement::SPtr internalDataXml = helper::TreeElement::create(id->getClassName());

    for (auto itdp = id->getParams().cbegin(); itdp != id->getParams().cend(); itdp++)
        internalDataXml->setAttribute((*itdp)->getName(), (*itdp)->getValueString());

    currXmlElem->insertEndChild(internalDataXml);
}

int res = assist::xml::XMLFactory::add<core::InternalDataContainer::InternalData>(&saveToXml, &loadFromXml);

}
