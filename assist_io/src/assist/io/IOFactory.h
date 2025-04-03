#pragma once

#include <unordered_map>
#include <typeindex>
#include <functional>
#include <memory>
#include <iostream>
#include <assist/core/helper/XmlLoader.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
// #include <assist/core/model/nodes/TaskNode.h>

// #include "InterfaceIO.h"

namespace assist::io
{

class IOFactory {
public:


        typedef std::shared_ptr<IOFactory> SPtr;
        typedef void (*Save_func )(core::helper::TreeElement::SPtr,void * );
        typedef void (*Load_func )(core::helper::TreeElement::SPtr,void * );

        static SPtr getRoot() {
            static SPtr root = nullptr;
            if (root==nullptr) {
                root=SPtr(new IOFactory());
            }
            return root;
        }


        // get this factory type info
        const std::type_info& getType() const { return m_type; }

    void add(std::type_info type, Save_func s,Load_func l) {
        for (unsigned i=0;i<m_childs.size();i++) {
            if (core::TaskNode::canCast(type,m_childs[i]->getType())) {
                m_childs[i]->add(type,s,l);
                return;
            }
        }


        //Add in current IOFactory
        IOFactory::SPtr new_child(new IOFactory(type,s,l));
        m_childs.push_back(new_child);



    }

    template<class T>
    static void add(Save_func s,Load_func l) {
        getRoot()->add(typeid(T),s,l);
    }

    IOFactory(const std::type_info & t,Save_func s, Load_func l)
    : m_type(t)
    , m_save_func(s)
    , m_load_func(l) {}

private:
    const std::type_info & m_type;
    Save_func m_save_func;
    Load_func m_load_func;
    core::helper::TreeElement::ChildElements m_childs;

    IOFactory()
    : m_type(typeid(IOFactory))
    , m_save_func(nullptr)
    , m_load_func(nullptr) {}

    // IOFactory(const std::type_info& t, Save_func s, Load_func l)
    //     : m_type(t)
    //     , m_save_func(s)
    //     , m_load_func(l) {}

};

}


// static void save_document(const std::string & fn);
// //Treeelmt::SPtr root =  XmlSaverFactory::save(typeid(core::Context), core::getContext());

// static bool save(const std::typeid & type, void*data);
// //find save function ==> call(data)

// static void add(const std::typeid & type,void*save_func(assist::core::helper::TreeElement::SPtr parent,void * data));
// //for all child from the base (root) find the save function and call it


/*************************************/
// previous implementation
// using SaverFunction = std::function<void(core::helper::TreeElement::SPtr, const void *)>;


// template <typename T>
// static void registerSaver(SaverFunction saverFunc)
// {
//     std::type_index typeId = std::type_index(typeid(T));
//     getSaverMap()[typeId] = saverFunc;

//     //parent-child relationships
//     registerInheritance<T>();
// }

// template <typename T>
// static bool save(core::helper::TreeElement::SPtr parent, const T *object)
// {
//     std::type_index typeId = std::type_index(typeid(*object));

//     // trying to find exact saver
//     auto saver = findSaver(typeId);
//     if (saver)
//     {
//         saver(parent, object);
//         return true;
//     }
//     return false;
// }

// static bool saveDocument(const std::string &filename, core::helper::TreeElement::SPtr root)
// {
//     return core::helper::XmlLoader::save_document(root, filename);
// }

// private:
// // saver functions
// static std::unordered_map<std::type_index, SaverFunction> &getSaverMap()
// {
//     static std::unordered_map<std::type_index, SaverFunction> instance;
//     return instance;
// }

// // parent type relationships
// static std::unordered_map<std::type_index, std::vector<std::type_index>> &getInheritanceMap()
// {
//     static std::unordered_map<std::type_index, std::vector<std::type_index>> instance;
//     return instance;
// }

// static SaverFunction findSaver(const std::type_index &typeId)
// {
//     // direct
//     auto it = getSaverMap().find(typeId);
//     if (it != getSaverMap().end())
//     {
//         return it->second;
//     }

//     //  parents
//     auto inheritIt = getInheritanceMap().find(typeId);
//     if (inheritIt != getInheritanceMap().end())
//     {
//         for (const auto &parentType : inheritIt->second)
//         {
//             auto saver = findSaver(parentType); //recursive search up the hierarchy
//             if (saver)
//             {
//                 return saver;
//             }
//         }
//     }


//     return nullptr;
// }


// template <typename T>
// static void registerInheritance()
// {

// }
// };
