#include <assist/core/model/InternalData.h>
#include <assist/core/model/BaseData.h>

namespace assist::core {



void InternalDataContainer::InternalData::loadFromXml(core::InternalDataContainer::InternalData * id, core::InternalDataContainer::InternalData::TreeElement::SPtr currXmlElem) {
    for (auto it=loadedInternalData->attributes().cbegin(); it!=loadedInternalData->attributes().cend(); it++) {
        this->setAttribute(it->first, it->second);
    }
}

void InternalDataContainer::InternalData::saveToXml(core::InternalDataContainer::InternalData * id, core::InternalDataContainer::InternalData::TreeElement::SPtr currXmlElem) {
    helper::TreeElement::SPtr internalDataXml = helper::TreeElement::create(this->getClassName());

    for (auto itdp = this->getParams().cbegin(); itdp != this->getParams().cend(); itdp++)
        internalDataXml->setAttribute((*itdp)->getName(), (*itdp)->getValueString());

    currXmlElem->insertEndChild(internalDataXml);
}

int res = XMLFactory::add<core::InternalDataContainer::InternalData>(&saveToXml,&loadFromXml);

}
