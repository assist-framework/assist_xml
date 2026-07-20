#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/Context.h>
#include <assist/treeio/TreeIOFactory.h>

namespace assist::treeio {

namespace TreeIO_InternalDataContainer {

    class TreeIOInternalDataCallback : public assist::core::CreationCallback {
    public:

        typedef std::shared_ptr<TreeIOInternalDataCallback> SPtr;

        TreeIOInternalDataCallback(core::InternalDataContainer * c,TreeElement * elmt)
        : m_loadedElements(elmt)
        {
            for (auto it=c->cbegin();it!=c->cend();it++) {
                auto ptr = it->second.get();
                const std::type_info & type = typeid(*ptr);
                componentCreated(ptr,type);
            }
        }

        virtual ~TreeIOInternalDataCallback() {}

        bool empty() override {
            return m_loadedElements == NULL;
        }

        bool has(const std::string & type) override {
            for (auto c : m_loadedElements->childs()) {
                if (c->Value() == type) {
                    return true;
                }
            }

            return false;
        }

        void clear(const std::string & type) override {
            std::vector<TreeElement *> to_remove;
            for (auto c : m_loadedElements->childs()) {
                if (c->Value() == type) {
                     to_remove.push_back(c);
//                    c->bind(m_container->getOwner());
                }
            }

            //Delete TreeIO component: avoids saving it twice afterwards
            for (unsigned i=0;i<to_remove.size();i++)
                 m_loadedElements->delChild(to_remove[i]);

        }

        void componentCreated(void * po,const std::type_info & t) override {
            if (m_loadedElements==NULL) return;

            //Find if internal data has already been loaded from view file
            for (auto c : m_loadedElements->childs()) {
                if (c->Value() == assist::core::helper::NameDecoder::decodeClassName(t)) {
                    // po->m_loadedElements = m_loadedElements->childs()[i];
                    TreeIOLoadFactory::invoke(po,t,c);
                    return;
                }
            }
        }
        static SPtr create(core::InternalDataContainer * c,TreeElement * e) {
            return SPtr(new TreeIOInternalDataCallback(c, e));
        }

    private:
        TreeElement * m_loadedElements;
    };


    static bool save(core::InternalDataContainer * c, TreeElement * parent) {
        for (auto it=c->cbegin();it!=c->cend();it++) {
            TreeElement * component = parent->addChild(it->second->getClassName());
            TreeIOSaveFactory::invoke(it->second,component);
        }
        parent->bind(c);
        return true;
    }

    static bool load(core::InternalDataContainer * c, TreeElement * parent) {
        c->addNotifyer(TreeIOInternalDataCallback::create(c,parent));
        return true;
    }


    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::InternalDataContainer>(&load);
        TreeIOSaveFactory::add<core::InternalDataContainer>(&save);
    }

}

}

