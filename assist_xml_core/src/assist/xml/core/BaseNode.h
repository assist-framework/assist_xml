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

    bool parse(const std::string & key,const std::string & val) {
        m_val_error = val;
        if (m_node == NULL) return false;

        m_pin = dynamic_cast<core::BaseConnectable *>(m_node->getNamedObject(key));

        if (m_pin == NULL) {
            std::cerr << "Node " << m_node->getName() << " (" << m_node->getClassName() << ") has no attribute "  << key << std::endl;
            return false;
        }

        m_connection_loading = ConnectionLoading::createFromLink(val);
        return m_connection_loading != NULL;
    }

    std::string toString() {
        return std::string(m_node->getName()) + "." + m_pin->getName() + "=" + m_val_error;
    }

    bool load() {
        return xml::XMLFactory::load(m_pin,m_connection_loading);
    }

private:
   core::BaseNode * m_node;
   core::BaseConnectable * m_pin;
   TreeElement::SPtr m_connection_loading;
   std::string m_val_error;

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

static void save_namespace(core::BaseNode * node, TreeElement::SPtr data,const std::set<std::string> & avail_namespace) {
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

static void save_template_namespace(core::BaseNode * node, TreeElement::SPtr data) {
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

static bool save(core::BaseNode * node, TreeElement::SPtr parent) {
    TreeElement::SPtr data = TreeElement::create(node->getClassName());

    save_template_namespace(node,data);

    for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
        xml::XMLFactory::save(*it,data);
    }

    if (auto l = dynamic_cast<core::BaseLinkContainer*>(node)) {
#ifdef NOINPUT
        auto it=l->getConnectableIterator();
        while (!it->end()) {
            xml::XMLFactory::save(it->get(),data);
            it->next();
        }
#endif
    }

    parent->insertEndChild(data);
    return true;
}

static bool load(core::BaseNode * node, TreeElement::SPtr parent) {
    // AssistConnectionLoading::steal_connections(e,obj);

    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "namespace") continue;
        if (it->first == "template") continue;

        auto connections=ConnectionLoading::splitLinks(it->second);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
//                std::cout << "C["<<connections[i] << "]" << std::endl;
                AssistConnectionLoading::SPtr l(new AssistConnectionLoading(node));
                if (l->parse(it->first,connections[i])) ConnectionLoading::add(l);
                else std::cerr << "Cannot parse connection " << parent->Value() << " : " << it->first << "=\"" << connections[i] << "\"" << std::endl;
            }
        } else if (auto p = node->getParam(it->first)) {
            xml::XMLFactory::load(p,parent);
        } else if (auto n = node->getNamedObject(it->first)) {
            xml::XMLFactory::load(n,parent);
        } else {
            std::cerr << node->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << node->getName() << std::endl;
        }
    }
    return true;
}

}

