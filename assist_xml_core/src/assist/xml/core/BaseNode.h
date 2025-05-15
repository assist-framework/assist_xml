#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

class AssistConnectionLoading : public BaseConnectionLoading {
public:
    typedef std::shared_ptr<AssistConnectionLoading> SPtr;

    AssistConnectionLoading(core::BaseNode * node)
    : m_node(node)
    , m_pin(NULL)
    {}

//    static void steal_connections(core::helper::TreeElement::SPtr rootElement,core::BaseNode::SPtr node) {
//        std::vector<std::string> toDelete;
//        for (auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
//            const std::string & value = it->second;
//            if (value[0] == ConnectionLoading::linkStr()[0]) {
//                SPtr l(new AssistConnectionLoading(node));
//                if (l->parse(it->first,it->second)) {
//                    ConnectionLoading::add(l);
//                    toDelete.push_back(it->first);
//                } else {
//                    std::cerr << "Cannot parse connection " << rootElement->Value() << " : " << it->first << "=\"" << it->second << "\"" << std::endl;
//                }
//            }
//        }

//        for (unsigned i=0;i<toDelete.size();i++) {
//            rootElement->delAttribute(toDelete[i]);
//        }
//    }

    bool parse(const std::string & key,const std::string & val) {
        if (m_node == NULL) return false;

        m_pin = m_node->getConnectable(key);

        if (m_pin == NULL) {
            std::cerr << "Node " << m_node->getName() << " (" << m_node->getClassName() << ") has no attribute "  << key << std::endl;
            return false;
        }

        m_connection_loading = core::helper::TreeElement::create("ConnectionLoading");

        auto n = val.find('.');
        if (n==val.npos) {
            m_connection_loading->setAttribute("pin",val.substr(1));
            return true;
        } else {
            std::string name_node_dst = val.substr(1,n-1);
            std::string name_pin_dst = val.substr(n+1);

            m_connection_loading->setAttribute("owner",name_node_dst);
            m_connection_loading->setAttribute("pin",name_pin_dst);
            return true;
        }

        return false;
    }

    std::string toString() {
        return std::string(" src_pin:") + m_pin->getName() + " err= " + error;
    }

    bool load() {
        return xml::XMLFactory::load(m_pin,m_connection_loading);
//         auto n = m_link.find('.');
//         if (n==m_link.npos) {
//             std::string name_dst = m_link.substr(1);
//             auto dst_node = core::Context::getRootContext()->getData(name_dst).lock();
//             if (dst_node == NULL) {
//                 error = "Data node  " + name_dst + " not found";
//                 return false;
//             }

//             auto c
////             c->addAttribute("");

//             bool loaded = false;
////             if (m_pin->canAddInput(dst_node.get())) {
////                 m_pin->addInput(dst_node.get());
////                 loaded = true;
////             }

////             if (dst_node.get()->canAddOutput(m_pin)) {
////                 dst_node.get()->addOutput(m_pin);
////                 loaded = true;
////             }
//             return loaded;
//         } else {
//             std::string name_node_dst = m_link.substr(1,n-1);
//             std::string name_pin_dst = m_link.substr(n+1);

//             auto dst_node = core::Context::getRootContext()->getNode(name_node_dst).lock();
//             if (dst_node == NULL) {
//                 error = "Node  " + name_node_dst + " not found";
//                 return false;
//             }

//             auto c = dst_node->getConnectable(name_pin_dst);
//             if (c==NULL) {
//                 error = "No connectable " + name_pin_dst + " in node " + dst_node->getName() + "(" + dst_node->getClassName() + ")";
//                 return false;
//             }

//             bool loaded = false;
//             if (m_pin->canAddInput(c)) {
//                 m_pin->addInput(c);
//                 loaded = true;
//             }

//             if (c->canAddOutput(m_pin)) {
//                 c->addOutput(m_pin);
//                 loaded = true;
//             }

//             return loaded;
//         }
    }

private:
   core::BaseNode * m_node;
   core::BaseConnectable * m_pin;
//   std::string m_link;
   std::string error;
   core::helper::TreeElement::SPtr m_connection_loading;

};

static std::map<std::string,std::set<std::string> > get_avail_template_namespace(const std::string & classname) {
    std::map<std::string,std::set<std::string> > res;
    for (auto it=core::ObjectFactory::getFactories().cbegin();it!=core::ObjectFactory::getFactories().cend();it++) {
        for (auto it_entry=it->second->iterator();! it_entry->end();it_entry->next()) {
            if (classname == it_entry->getClassName()) {
                res[it_entry->getTemplate()].insert(it_entry->getNamespace());
            }
        }
    }
    return res;
}

static void save_namespace(core::BaseNode * node, core::helper::TreeElement::SPtr data,const std::set<std::string> & avail_namespace) {
    if (avail_namespace.size() == 1) {
        auto namespace_fac = *avail_namespace.cbegin();

        if (node->getNamespaceName() != namespace_fac) {
            std::cerr << "Cannot find namespace at run time " << node->getClassName() << " has namespace " << node->getNamespaceName() << " but factory has only one namespace " << namespace_fac << std::endl;
            data->setAttribute("namespace",node->getNamespaceName());
        } //else no need to save namespace
    } else {
        auto it = avail_namespace.find(node->getNamespaceName());

        if (it==avail_namespace.cend()) {
            std::cerr << "Cannot find namespace at run time " << node->getClassName() << " has namespace " << node->getNamespaceName() << " but factory has not this namespace " << std::endl;
        }

        data->setAttribute("namespace",node->getNamespaceName());
    }
}

static void save_template_namespace(core::BaseNode * node, core::helper::TreeElement::SPtr data) {
    auto avail_templates_namespace = get_avail_template_namespace(node->getClassName());

    if (avail_templates_namespace.size() == 1) {
        auto template_fac = avail_templates_namespace.cbegin()->first;

        if (node->getTemplateName() != template_fac) {
            std::cerr << "Cannot find template at run time " << node->getClassName() << " has template " << node->getTemplateName() << " but factory has only one template " << template_fac << std::endl;
            data->setAttribute("template",node->getTemplateName());
            data->setAttribute("namespace",node->getNamespaceName());
        } else {
            //no need to save template
            save_namespace(node,data,avail_templates_namespace.cbegin()->second);
        }
    } else {
        auto it = avail_templates_namespace.find(node->getTemplateName());

        data->setAttribute("template",node->getTemplateName());
        if (it==avail_templates_namespace.cend()) {
            std::cerr << "Cannot find template at run time " << node->getClassName() << " has template " << node->getTemplateName() << " but factory has not this template " << std::endl;
            data->setAttribute("namespace",node->getNamespaceName());
        } else {
            save_namespace(node,data,it->second);
        }
    }
}

static bool save(core::BaseNode * node, core::helper::TreeElement::SPtr parent) {
    core::helper::TreeElement::SPtr data = core::helper::TreeElement::create(node->getClassName());

    save_template_namespace(node,data);

    for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
        xml::XMLFactory::save(*it,data);
    }

    if (auto l = dynamic_cast<core::BaseLinkContainer*>(node)) {
        auto it=l->getConnectableIterator();
        while (!it->end()) {
            xml::XMLFactory::save(it->get(),data);
            it->next();
        }
    }

    parent->insertEndChild(data);
    return true;
}

static bool load(core::BaseNode * node, core::helper::TreeElement::SPtr parent) {
    // AssistConnectionLoading::steal_connections(e,obj);

    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "namespace") continue;
        if (it->first == "template") continue;

        if (it->second[0] == ConnectionLoading::linkStr()[0]) { //steal_connections
            AssistConnectionLoading::SPtr l(new AssistConnectionLoading(node));
            if (l->parse(it->first,it->second)) ConnectionLoading::add(l);
        } else if (auto p = node->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else if (auto n = node->getConnectable(it->first)) {
            xml::XMLFactory::load(n,parent);
        } else {
            std::cerr << node->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << node->getName() << std::endl;
        }
    }
    return true;
}

}

