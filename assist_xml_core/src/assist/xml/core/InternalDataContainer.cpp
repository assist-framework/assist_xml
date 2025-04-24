#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XMLInternalDataLoading.h>

namespace assist::xml::InternalDataContainer {

static void save(core::InternalDataContainer * c, core::helper::TreeElement::SPtr parent) {
    // void InternalDataContainer::saveToXml(helper::TreeElement::SPtr currXmlElem) {
    //     for (auto itd=m_internalData.cbegin();itd!=m_internalData.cend();itd++) {
    //         core::InternalDataContainer::InternalData::SPtr d = (*itd).second;
    //         d->saveToXml(currXmlElem);
    //     }

    //     //Save back all the unused XML elements
    //     for (auto it=getXmlElements()->childs().cbegin();it!=getXmlElements()->childs().cend();it++) {
    //         core::helper::TreeElement::SPtr e = *it;
    //         currXmlElem->insertEndChild(e);
    //     }
    // }
}

static void load(core::InternalDataContainer * c, core::helper::TreeElement::SPtr parent) {
    XMLInternalDataLoading::SPtr loader(new XMLInternalDataLoading(parent));
    loader->setXmlElements(c);
    c->setInternalDataLoading(loader);
    //    for (auto it=elem->childs().cbegin();it!=elem->childs().cend();it++) {
    //        std::cout << "SET XML" << (*it)->Value() << std::endl;
    //        setXmlElements((*it));
    //    }
}

int res = XMLFactory::add<core::InternalDataContainer>(&save,&load);

}

