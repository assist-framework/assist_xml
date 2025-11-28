#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

namespace XML_InternalDataContainer {

    class XmlInternalDataCallback : public assist::core::CreationCallback {
    public:

        typedef std::shared_ptr<XmlInternalDataCallback> SPtr;

        XmlInternalDataCallback(core::InternalDataContainer * c,std::shared_ptr<TreeElement> xml)
            : m_loadedXMLElements(xml) {
            for (auto it=c->cbegin();it!=c->cend();it++) {
                auto ptr = it->second.get();
                componentCreated(ptr,typeid(*it->second.get()));
            }
        }

        bool empty() override {
            return m_loadedXMLElements == NULL;
        }

        bool has(const std::string & type) override {
            for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
                if (m_loadedXMLElements->childs()[i]->Value() == type) {
                    return true;
                }
            }

            return false;
        }

        void clear(const std::string & type) {
            std::vector<TreeElement *> to_remove;
            for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
                if (m_loadedXMLElements->childs()[i]->Value() == type) {
                    to_remove.push_back(m_loadedXMLElements->childs()[i]);
                }
            }

            //Delete XML component: avoids saving it twice afterwards
            for (unsigned i=0;i<to_remove.size();i++)
                m_loadedXMLElements->removeChild(to_remove[i]);

        }

        void componentCreated(void * po,const std::type_info & t) override {
            if (m_loadedXMLElements==NULL) return;

            //Find if internal data has already been loaded from view file
            for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
                if (m_loadedXMLElements->childs()[i]->Value() == assist::core::helper::NameDecoder::decodeClassName(t)) {
                    // po->m_loadedXMLElements = m_loadedXMLElements->childs()[i];
                    assist::xml::XMLLoadFactory::invoke(po,t,m_loadedXMLElements->childs()[i]);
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

        static SPtr create(core::InternalDataContainer * c,std::shared_ptr<TreeElement> e) {
            return SPtr(new XmlInternalDataCallback(c, e));
        }

    private:
        std::shared_ptr<TreeElement> m_loadedXMLElements;
    };


    static bool save(core::InternalDataContainer * c, TreeElement * parent) {
        for (auto it=c->cbegin();it!=c->cend();it++) {
            TreeElement * component = parent->createChild(it->second->getClassName());
            xml::XMLSaveFactory::invoke(it->second,component);
        }
        return true;
    }

    static bool load(core::InternalDataContainer * c, TreeElement * parent) {
        c->addNotifyer(XmlInternalDataCallback::create(c,parent->getWptr().lock()));
        return true;
    }


    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::InternalDataContainer>(&load);
        XMLSaveFactory::add<core::InternalDataContainer>(&save);
    }

}

}

