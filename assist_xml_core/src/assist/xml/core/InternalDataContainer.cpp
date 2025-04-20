#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::InternalDataContainer {

class XMLInternalDataLoading : public core::InternalDataContainer::InternalDataLoading {
public:

    typedef std::shared_ptr<XMLInternalDataLoading> SPtr;

    XMLInternalDataLoading(core::helper::TreeElement::SPtr xml)
    : m_loadedXMLElements(xml) {}

    bool has(const std::string & type) override {
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == type) {
                return true;
            }
        }

        return false;
    }

    void clear(const std::string & type) {
        std::vector<core::helper::TreeElement::SPtr> to_remove;
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == type) {
                to_remove.push_back(m_loadedXMLElements->childs()[i]);
            }
        }

        //Delete XML component: avoids saving it twice afterwards
        for (unsigned i=0;i<to_remove.size();i++)
            m_loadedXMLElements->removeChild(to_remove[i]);

    }

    void internalDataCreated(core::InternalDataContainer::InternalData * i) override {
        initFromXML(i);
    }

    inline void setXmlElements(core::InternalDataContainer * c) {
        for (auto it=c->cbegin();it!=c->cend();it++) {
            auto ptr = it->second.get();
            initFromXML(ptr);
        }
    }


    inline void initFromXML(core::InternalDataContainer::InternalData * po) {
        // if (m_loadedXMLElements==NULL) return;

        //Find if internal data has already been loaded from view file
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == po->getClassName()) {
                // po->m_loadedXMLElements = m_loadedXMLElements->childs()[i];
                po->loadFromXml(m_loadedXMLElements->childs()[i]);
                m_loadedXMLElements->removeChild(m_loadedXMLElements->childs()[i]);
                return;
            }
        }
    }

    // template<class CLASS>
    // std::shared_ptr<CLASS> get_from_xml() {
    //     size_t hash = typeid(CLASS).hash_code();
    //     auto it = m_internalData.find(hash);
    //     if (it==m_internalData.cend()) {
    //         if (m_loadedXMLElements==NULL) return NULL;

    //         for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
    //             if (m_loadedXMLElements->childs()[i]->Value() == helper::NameDecoder::decodeClassName(typeid(CLASS))) {
    //                 std::shared_ptr<CLASS> ptr = std::shared_ptr<CLASS>(new CLASS());
    //                 m_internalData[hash] = ptr;
    //                 initFromXML(ptr.get());
    //                 return ptr;
    //             }
    //         }

    //         return NULL;
    //     } else return std::dynamic_pointer_cast<CLASS>(it->second);
    // }

private:
    core::helper::TreeElement::SPtr m_loadedXMLElements;
};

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

