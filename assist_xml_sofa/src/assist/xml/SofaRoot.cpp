#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>

namespace assist::xml::SofaRoot {

    // , m_loaded(NULL)
    // core::helper::TreeElement::SPtr m_loaded;
    
// inline void load_sofa_root(core::helper::TreeElement::SPtr c) {
//    if (c->Attribute("id")) {
//        size_t id;
//        c->getAttribute("id",id);
//        auto node = core::Context::getRootContext()->getNode(id).lock();
//        if (auto sofa = std::dynamic_pointer_cast<SofaObject>(node)) {
//            sofa->load_object(c);
//            return;
//        }
//    }

//    core::Context::getRootContext()->load_treeElement(c);
// }

    
    
// core::helper::TreeElement::SPtr getLoadedData(sofa::core::objectmodel::BaseObject * obj) {
//     if (m_loaded == NULL) return NULL;

//     for (unsigned i=0;i<m_loaded->childs().size();i++) {
//         if (m_loaded->childs()[i]->Value() == obj->getClassName()) {
//             if (m_loaded->childs()[i]->Attribute("name") &&
//                 m_loaded->childs()[i]->Attribute("name") != obj->getName()) continue;

//             return m_loaded->childs()[i];
//         }
//     }

//     return NULL;
// }

// core::helper::TreeElement::SPtr getLoadedData(sofa::core::objectmodel::BaseNode * node) {
//     if (m_loaded == NULL) return NULL;

//     for (unsigned i=0;i<m_loaded->childs().size();i++) {
//         if (m_loaded->childs()[i]->Value() == "Node") {
//             if (m_loaded->childs()[i]->Attribute("name") &&
//                 m_loaded->childs()[i]->Attribute("name") != node->getName()) continue;

//             return m_loaded->childs()[i];
//         }
//     }
//     return NULL;
// }


void load(sofaplugin::SofaRoot * root,core::helper::TreeElement::SPtr node) {
    // m_loaded = node;
    // for (auto it=node->attributes().cbegin();it!=node->attributes().cend();it++) {
    //     if (it->first == "classname") continue;
    //     else if (it->first == "template") continue;
    //     else if (it->first == "id") continue;
    //     else setAttribute(it->first,it->second);
    // }

    // if (! d_filename.getValue().empty()) {
    //     load_sofa();
    // };

    // for (unsigned i=0;i<node->childs().size();i++) {
    //     load_sofa_root(node->childs()[i]);
    // }
}

void save(sofaplugin::SofaRoot * root,core::helper::TreeElement::SPtr node) {

}
    
int res = XMLFactory::add<sofaplugin::SofaRoot>(&save,&load);

}
