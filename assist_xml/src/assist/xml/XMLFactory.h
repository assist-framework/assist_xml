#pragma once

#include <unordered_map>
#include <typeindex>
#include <functional>
#include <memory>
#include <iostream>
#include <assist/xml/TreeElement.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <cxxabi.h>
#include <assist/core/factory/TreeFactory.h>

// namespace assist::xml {

// class XMLFactory {
// public:

//     typedef std::shared_ptr<XMLFactory> SPtr;
//     typedef bool (*Save_func )(void *,TreeElement *);
//     typedef bool (*Load_func )(void *,TreeElement *);

//     static XMLFactory * getRoot();

//     // get this factory type info
//     const std::type_info& getType() const { return m_type; }

//     template<class T>
//     static int add(bool (*save_func )(T *,TreeElement *),
//                    bool (*load_func )(T *,TreeElement *)) {
//         getRoot()->add_root(typeid(T),(Save_func) save_func,(Load_func) load_func);
//         return 0;
//     }

//     XMLFactory(const std::type_info & t,Save_func s, Load_func l)
//     : m_type(t)
//     , m_save_func(s)
//     , m_load_func(l) {}

//     const std::set<XMLFactory::SPtr>  & getChilds() {
//         return m_childs;
//     }

//     std::string getTypeName() {
//         return core::helper::NameDecoder::decodeClassName(m_type);
//     }

//     template<class T>
//     static inline bool save(T * data,TreeElement * src) {
//         const std::type_info & real_type = typeid(*data);
//         void * real_data = core::helper::AbiCast::abi_dynamic_cast(data,typeid(T),real_type);
//         return save(real_data,real_type,src);
//     }

//     template<class T>
//     static inline bool load(T * data,TreeElement * src) {
//         const std::type_info & real_type = typeid(*data);
//         void * real_data = core::helper::AbiCast::abi_dynamic_cast(data,typeid(T),real_type);
//         return load(real_data,real_type,src);
//     }

//     template<class T>
//     static inline bool save(std::shared_ptr<T> data,TreeElement * src) { return save(data.get(),src); }

//     template<class T>
//     static inline bool load(std::shared_ptr<T> data,TreeElement * src) { return load(data.get(),src); }

//     // template<class T1,class T2>
//     // static inline bool save_super(T2 * data,TreeElement * src) { return save<T1>((T1*) data,src); }

//     // template<class T1,class T2>
//     // static inline bool load_super(T2 * data,TreeElement * src) { return load<T1>((T1*) data,src); }

// // private:
//     static inline bool save(void * data,const std::type_info & t,TreeElement * root) {
//         for (auto it=getRoot()->m_childs.cbegin();it!=getRoot()->m_childs.cend();it++) {
//             if ((*it)->canCast(t)) {
//                 return (*it)->doSave(data,t,root);
//             }
//         }

//         std::cerr << "Cannot find save function for type " << core::helper::NameDecoder::decodeFullName(t) << std::endl;
//         return false;
//     }

//     static bool load(void * data,const std::type_info & t,TreeElement * src) {
//         for (auto it=getRoot()->m_childs.cbegin();it!=getRoot()->m_childs.cend();it++) {
//             if ((*it)->canCast(t)) {
//                 return (*it)->doLoad(data,t,src);
//             }
//         }

//         std::cerr << "Cannot find load function for type " << core::helper::NameDecoder::decodeFullName(t) << std::endl;
//         return false;
//     }

// private:
//     const std::type_info & m_type;
//     Save_func m_save_func;
//     Load_func m_load_func;
//     std::set<XMLFactory::SPtr> m_childs;

//     XMLFactory()
//     : m_type(typeid(XMLFactory))
//     , m_save_func(nullptr)
//     , m_load_func(nullptr) {}


//     void add_child(const std::type_info & type, Save_func s,Load_func l) {
//         for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
//             XMLFactory::SPtr child = *it;
//             if (canUpCast(type,child->getType())) {
//                 child->add_child(type,s,l);
//             }
//         }

//         if (canUpCast(type,getType())) insert_child(type,s,l);
//     }

//     void add_root(const std::type_info & type, Save_func s,Load_func l) {
//         bool added = false;
//         for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
//             XMLFactory::SPtr child = *it;
//             if (canUpCast(type,child->getType())) {
//                 child->add_child(type,s,l);
//                 added = true;
//             }
//         }

//         if (! added) insert_child(type,s,l);
//     }

//     bool doSave(void * data,const std::type_info & t,TreeElement * src) {
//         for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
//             if ((*it)->canCast(t)) {
//                 return (*it)->doSave(data,t,src);
//             }
//         }

//         void * data_cast = core::helper::AbiCast::abi_dynamic_cast(data,t,m_type);
//         if (!data_cast) {
//             std::cerr << "[XML] Error cannot cast " << core::helper::NameDecoder::decodeFullName(t) << " to " << core::helper::NameDecoder::decodeFullName(m_type) << std::endl;
//             return false;
//         }

//         return m_save_func(data_cast,src);
//     }

//     bool doLoad(void * data,const std::type_info & t,TreeElement * src) {
//         for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
//             if ((*it)->canCast(t)) {
//                 return (*it)->doLoad(data,t,src);
//             }
//         }

//         void * data_cast = core::helper::AbiCast::abi_dynamic_cast(data,t,m_type);
//         if (!data_cast) {
//             std::cerr << "[XML] Error cannot cast " << core::helper::NameDecoder::decodeFullName(t) << " to " << core::helper::NameDecoder::decodeFullName(m_type) << std::endl;
//             return false;
//         }

//         return m_load_func(data_cast,src);
//     }

//     bool has_child(const std::type_info & type) const {
//         for (auto & c : m_childs) {
//             if (c->getType() == type)
//                 return true;
//         }
//         return false;
//     }

//     void insert_child(const std::type_info & type, Save_func s,Load_func l) {
//         if (type == getType()) return;
//         if (has_child(type)) return;

//         //Add in current IOFactory
//         XMLFactory::SPtr new_child(new XMLFactory(type,s,l));

//         //test if child at current level are child of current type
//         std::vector<XMLFactory::SPtr> toRemove;
//         for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
//             if (canUpCast((*it)->getType(),type))
//                 toRemove.push_back(*it);
//         }

//         //if yes, add all the child to the current child and remove from the current level
//         for (unsigned i=0;i<toRemove.size();i++) {
//             new_child->m_childs.insert(toRemove[i]);
//             m_childs.erase(toRemove[i]);
//         }

//         m_childs.insert(new_child);
//     }

//     bool canCast(const std::type_info & from) {
//         return canUpCast(from,m_type);
//     }

//     // bool do_upcast_hack(const __cxxabiv1::__class_type_info* from, const __cxxabiv1::__class_type_info* to, void** ptr) {
//     //     struct FriendlyClass : public __cxxabiv1::__class_type_info {
//     //         using __cxxabiv1::__class_type_info::__do_upcast;
//     //     };
//     //     return static_cast<const FriendlyClass*>(from)->__do_upcast(to, ptr);
//     // }

//     // void * abi_dynamic_cast(void* basePtr, const std::type_info& from, const std::type_info& to) {
//     //     //same type cast
//     //     if (from == to) return basePtr;

//     //     // Vérifier si "from" est une classe polymorphe
//     //     const __cxxabiv1::__class_type_info * abi_to = dynamic_cast<const __cxxabiv1::__class_type_info*>(&to);
//     //     if (! abi_to) return nullptr;

//     //     const __cxxabiv1::__class_type_info * abi_from = dynamic_cast<const __cxxabiv1::__class_type_info*>(&from);
//     //     if (! abi_from) return nullptr;

//     //     //downcast =+> dynamic_cast
//     //     void * res = __cxxabiv1::__dynamic_cast(basePtr, abi_from, abi_to, -1);
//     //     if (res) return res;

//     //     void * buffer = basePtr;
//     //     if (do_upcast_hack(abi_from,abi_to,&buffer)) return buffer;

//     //     return nullptr; // Cast impossible
//     // }


//     static inline bool canUpCast(const std::type_info & from, const std::type_info & to) {
//         return core::helper::AbiCast::can_UpCast(from,to);
//     }


// };


namespace assist::xml {

struct XMLSaveTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[XMLSaveTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

};

struct XMLLoadTag{

    static bool defaultHandler(void * /*data*/, const std::type_info & runtime_type, TreeElement*) {
        // not found in top-level children
        std::cerr << "[XMLLoadTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;

        return false;
    }

};

// Factory pour le SAVE de n’importe quel type T
using XMLSaveFactory = assist::core::TreeFactory<
    struct XMLSaveTag,    // Tag unique
    bool,                 // RETURN
    TreeElement*          // ARGS...
>;

// Factory pour le LOAD de n’importe quel type T
using XMLLoadFactory = assist::core::TreeFactory<
    struct XMLLoadTag,    // Tag unique
    bool,                 // RETURN
    TreeElement*          // ARGS...
>;

}

// }
