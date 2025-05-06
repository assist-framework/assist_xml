#pragma once

#include <unordered_map>
#include <typeindex>
#include <functional>
#include <memory>
#include <iostream>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/xml/XmlLoader.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <cxxabi.h>

namespace assist::xml {

class XMLFactory {
public:

    typedef std::shared_ptr<XMLFactory> SPtr;
    typedef void (*Save_func )(void *,core::helper::TreeElement::SPtr);
    typedef void (*Load_func )(void *,core::helper::TreeElement::SPtr);

    static XMLFactory * getRoot();

    // get this factory type info
    const std::type_info& getType() const { return m_type; }

    template<class T>
    static int add(void (*save_func )(T *,core::helper::TreeElement::SPtr),
                   void (*load_func )(T *,core::helper::TreeElement::SPtr)) {
        getRoot()->add(typeid(T),(Save_func) save_func,(Load_func) load_func);
        return 0;
    }

    XMLFactory(const std::type_info & t,Save_func s, Load_func l)
    : m_type(t)
    , m_save_func(s)
    , m_load_func(l) {}

    const std::set<XMLFactory::SPtr>  & getChilds() {
        return m_childs;
    }

    std::string getTypeName() {
        return core::helper::NameDecoder::decodeClassName(m_type);
    }

    template<class T>
    static inline bool save(T * data,core::helper::TreeElement::SPtr src) {
        const std::type_info & real_type = typeid(*data);
        void * real_data = core::helper::AbiCast::abi_dynamic_cast(data,typeid(T),real_type);
        return save(real_data,real_type,src);
    }

    template<class T>
    static inline bool load(T * data,core::helper::TreeElement::SPtr src) {
        const std::type_info & real_type = typeid(*data);
        void * real_data = core::helper::AbiCast::abi_dynamic_cast(data,typeid(T),real_type);
        return load(real_data,real_type,src);
    }

    template<class T>
    static inline bool save(std::shared_ptr<T> data,core::helper::TreeElement::SPtr src) { return save(data.get(),src); }

    template<class T>
    static inline bool load(std::shared_ptr<T> data,core::helper::TreeElement::SPtr src) { return load(data.get(),src); }

// private:
    static inline bool save(void * data,const std::type_info & t,assist::core::helper::TreeElement::SPtr root) {
        for (auto it=getRoot()->m_childs.cbegin();it!=getRoot()->m_childs.cend();it++) {
            if ((*it)->canCast(t)) {
                return (*it)->doSave(data,t,root);
            }
        }

        std::cerr << "Cannot find save function for type " << core::helper::NameDecoder::decodeFullName(t) << std::endl;
        return false;
    }

    static bool load(void * data,const std::type_info & t,core::helper::TreeElement::SPtr src) {
        for (auto it=getRoot()->m_childs.cbegin();it!=getRoot()->m_childs.cend();it++) {
            if ((*it)->canCast(t)) {
                return (*it)->doLoad(data,t,src);
            }
        }

        std::cerr << "Cannot find load function for type " << core::helper::NameDecoder::decodeFullName(t) << std::endl;
        return false;
    }

private:
    const std::type_info & m_type;
    Save_func m_save_func;
    Load_func m_load_func;
    std::set<XMLFactory::SPtr> m_childs;

    XMLFactory()
    : m_type(typeid(XMLFactory))
    , m_save_func(nullptr)
    , m_load_func(nullptr) {}

    void add(const std::type_info & type, Save_func s,Load_func l) {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            XMLFactory::SPtr child = *it;
            if (canUpCast(type,child->getType())) {
                child->add(type,s,l);
                // return;
            }
        }

        if (this == this->getRoot()) insert_child(type,s,l);
        else if (canUpCast(type,getType())) insert_child(type,s,l);
    }

    bool doSave(void * data,const std::type_info & t,core::helper::TreeElement::SPtr src) {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if ((*it)->canCast(t)) {
                return (*it)->doSave(data,t,src);
            }
        }

        void * data_cast = core::helper::AbiCast::abi_dynamic_cast(data,t,m_type);
        if (!data_cast) {
            std::cerr << "[XML] Error cannot cast " << core::helper::NameDecoder::decodeFullName(t) << " to " << core::helper::NameDecoder::decodeFullName(m_type) << std::endl;
            return false;
        }

        m_save_func(data_cast,src);
        return true;
    }

    bool doLoad(void * data,const std::type_info & t,core::helper::TreeElement::SPtr src) {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if ((*it)->canCast(t)) {
                return (*it)->doLoad(data,t,src);
            }
        }

        void * data_cast = core::helper::AbiCast::abi_dynamic_cast(data,t,m_type);
        if (!data_cast) {
            std::cerr << "[XML] Error cannot cast " << core::helper::NameDecoder::decodeFullName(t) << " to " << core::helper::NameDecoder::decodeFullName(m_type) << std::endl;
            return false;
        }

        m_load_func(data_cast,src);
        return true;
    }

    void insert_child(const std::type_info & type, Save_func s,Load_func l) {
        //Add in current IOFactory
        XMLFactory::SPtr new_child(new XMLFactory(type,s,l));

        //test if child at current level are child of current type
        std::vector<XMLFactory::SPtr> toRemove;
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if (canUpCast((*it)->getType(),type))
                toRemove.push_back(*it);
        }

        //if yes, add all the child to the current child and remove from the current level
        for (unsigned i=0;i<toRemove.size();i++) {
            new_child->m_childs.insert(toRemove[i]);
            m_childs.erase(toRemove[i]);
        }

        m_childs.insert(new_child);
    }

    bool canCast(const std::type_info & from) {
        return canUpCast(from,m_type);
    }

    // bool do_upcast_hack(const __cxxabiv1::__class_type_info* from, const __cxxabiv1::__class_type_info* to, void** ptr) {
    //     struct FriendlyClass : public __cxxabiv1::__class_type_info {
    //         using __cxxabiv1::__class_type_info::__do_upcast;
    //     };
    //     return static_cast<const FriendlyClass*>(from)->__do_upcast(to, ptr);
    // }

    // void * abi_dynamic_cast(void* basePtr, const std::type_info& from, const std::type_info& to) {
    //     //same type cast
    //     if (from == to) return basePtr;

    //     // Vérifier si "from" est une classe polymorphe
    //     const __cxxabiv1::__class_type_info * abi_to = dynamic_cast<const __cxxabiv1::__class_type_info*>(&to);
    //     if (! abi_to) return nullptr;

    //     const __cxxabiv1::__class_type_info * abi_from = dynamic_cast<const __cxxabiv1::__class_type_info*>(&from);
    //     if (! abi_from) return nullptr;

    //     //downcast =+> dynamic_cast
    //     void * res = __cxxabiv1::__dynamic_cast(basePtr, abi_from, abi_to, -1);
    //     if (res) return res;

    //     void * buffer = basePtr;
    //     if (do_upcast_hack(abi_from,abi_to,&buffer)) return buffer;

    //     return nullptr; // Cast impossible
    // }


    static bool canUpCast(const std::type_info & from, const std::type_info & to) {
        if (from == to) return true; // Même type

        // Vérifier si "to" est une classe polymorphe
        const auto* abi_to = dynamic_cast<const __cxxabiv1::__class_type_info*>(&to);
        if (!abi_to) return false;

        //        // Vérifier si "from" est aussi une classe polymorphe
        //        const auto* abi_from = dynamic_cast<const __cxxabiv1::__class_type_info*>(&from);
        //        if (!abi_from) return false;

        // Vérifier si un upcast est possible
        void* buffer = nullptr;
        if (from.__do_upcast(abi_to, &buffer)) return true;
        //        if (to.__do_upcast(abi_from, &buffer)) return true;

        // Vérifier si un downcast serait possible (simulation de __dynamic_cast)
        //        return __cxxabiv1::__dynamic_cast(static_cast<void*>(nullptr), abi_from, abi_to, -1) != nullptr;
        return false;
    }


};




class XmlLoader {
public:

    // static const char * version(const std::string filename);

    static std::string version(const std::string &filename);


    static core::helper::TreeElement::SPtr load_document(const std::string filename);

    static bool save_document(core::helper::TreeElement::SPtr root, const std::string filename);

};

}
