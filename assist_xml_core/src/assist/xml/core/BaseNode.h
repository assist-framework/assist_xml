#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>

namespace assist::xml {

class AssistConnectionLoading : public BaseConnectionLoading {
public:
    typedef std::shared_ptr<AssistConnectionLoading> SPtr;

    AssistConnectionLoading(core::BaseNode * node)
    : m_node(node)
    , m_pin(NULL)
    {}

    bool parse(const std::string & key,const std::string & val) {
//        m_val_error = val;
//        if (m_node == NULL) return false;

//        m_pin = dynamic_cast<core::BaseConnectable *>(m_node->getNamedObject(key));

//        if (m_pin == NULL) {
//            std::cerr << "Node " << m_node->getName() << " (" << m_node->getClassName() << ") has no attribute "  << key << std::endl;
//            return false;
//        }

//        m_connection_loading = BaseConnectionLoading::createFromLink(val);
//        return m_connection_loading != NULL;
        return false;
    }

    std::string toString() {
        return std::string(m_node->getName()) + "." + m_pin->getName() + "=" + m_val_error;
    }

    bool load() {
//        return xml::XMLFactory::load(m_pin,m_connection_loading.get());
        return false;
    }

private:
   core::BaseNode * m_node;
   core::BaseConnectable * m_pin;
   const std::string m_xml;
   std::string m_val_error;
};


static BaseConnectionLoading::SPtr create_connection_loading(core::BaseNode * node, const std::string & key, const std::string & val) {
    std::cout << "LOADINGLDFKNJSLFJ :: " << key << std::endl;

//    AssistConnectionLoading::SPtr l(new AssistConnectionLoading(node,connections[i]));
//    if (l->parse(it->first,connections[i])) parent->getRoot()->add_connection(l);
    return NULL;
}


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

static void save_namespace(core::BaseNode * node, TreeElement * data,const std::set<std::string> & avail_namespace) {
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

static void save_template_namespace(core::BaseNode * node, TreeElement * data) {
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

static bool save(core::BaseNode * node, TreeElement * parent) {
    TreeElement * data = parent->createChild(node->getClassName());

    save_template_namespace(node,data);

    for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
        xml::XMLFactory::save(*it,data);
    }

    if (auto l = dynamic_cast<core::BaseLinkContainer*>(node)) {
        for (auto it=l->getDataListInputs().cbegin();it!=l->getDataListInputs().cbegin();it++) xml::XMLFactory::save(*it,parent);
        for (auto it=l->getDataOuts().cbegin();it!=l->getDataOuts().cbegin();it++) xml::XMLFactory::save(*it,parent);
        for (auto it=l->getInOutputLinks().cbegin();it!=l->getInOutputLinks().cbegin();it++) xml::XMLFactory::save(*it,parent);
        for (auto it=l->getInputLinks().cbegin();it!=l->getInputLinks().cbegin();it++) xml::XMLFactory::save(*it,parent);
        for (auto it=l->getOutputLinks().cbegin();it!=l->getOutputLinks().cbegin();it++) xml::XMLFactory::save(*it,parent);
        for (auto it=l->getOutputSignals().cbegin();it!=l->getOutputSignals().cbegin();it++) xml::XMLFactory::save(*it,parent);
        for (auto it=l->getTasks().cbegin();it!=l->getTasks().cbegin();it++) xml::XMLFactory::save(*it,parent);
    }

    return true;
}


//virtual core::NamedObject * getNamedObject(const std::string & name) override {
//}

core::BaseConnectable * getConnectableObject(core::BaseNode * c,const std::string & name) {
    if (core::BaseLinkContainer * link = dynamic_cast<core::BaseLinkContainer *>(c)) {
        if (auto res = link->getInputLink(name)) return res;
        if (auto res = link->getOutputLink(name)) return res;
        if (auto res = link->getInOutputLink(name)) return res;
        if (auto res = link->getOutputSignal(name)) return res;
        if (auto res = link->getDataListInput(name)) return res;
        if (auto res = link->getDataOut(name)) return res;
    }

    return NULL;
}

core::BaseLocalTask * getTaskObject(core::BaseNode * c,const std::string & name) {
    if (core::BaseLinkContainer * link = dynamic_cast<core::BaseLinkContainer *>(c)) {
        for (unsigned i=0;i<link->getTasks().size();i++) {
            core::BaseLocalTask * input = link->getTasks()[i]->asInput()->getFromName(name);
            if (input) return input;
        }
    }

    return NULL;
}

static bool load(core::BaseNode * node, TreeElement * parent) {
    // AssistConnectionLoading::steal_connections(e,obj);

    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "namespace") continue;
        if (it->first == "template") continue;

        auto connections=BaseConnectionLoading::splitLinks(it->second);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                if (auto l = create_connection_loading(node,it->first,connections[i])) parent->getRoot()->add_connection(l);
                else std::cerr << "Cannot parse connection " << parent->Value() << " : " << it->first << "=\"" << connections[i] << "\"" << std::endl;
            }
        } else if (auto p = node->getParam(it->first)) {
            xml::XMLFactory::load(p,parent);
        } else if (auto n = getConnectableObject(node,it->first)) {
            xml::XMLFactory::load(n,parent);
        } else if (auto n = getTaskObject(node,it->first)) {
            xml::XMLFactory::load(n,parent);
        } else {
            std::cerr << node->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << node->getName() << std::endl;
        }
    }
    return true;
}




}

