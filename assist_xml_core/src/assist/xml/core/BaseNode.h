#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/core/Context.h>

namespace assist::xml {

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

template<class T>
class LinkConnectionLoading : public BaseConnectionLoading {
public:

    LinkConnectionLoading(T * l,const std::string & x)
    : m_link(l)
    , m_xml(x)
    {}

    bool load() override {
        auto n = m_xml.find('.');
        if (n==m_xml.npos) {
            std::string datanode = m_xml.substr(1);
            core::BaseDataSignal * node = dynamic_cast<core::BaseDataSignal*>(core::Context::getRootContext()->getData(datanode).lock().get());
            if (node) {
                m_link->connect(node);
                if (m_link->isConnected(node)) {
                    return true;
                } else {
                    error << "Cannot connect " << m_link->getName() << " with " << node->getName() << datanode;
                }
            } else {
                error << "no node found with name " << datanode;
            }
        } else {
            std::string name_node_dst = m_xml.substr(1,n-1);
            std::string name_pin_dst = m_xml.substr(n+1);
            core::BaseNode * node = core::Context::getRootContext()->getNode(name_node_dst).get();

            if (node) {
                if (auto pin = dynamic_cast<core::BaseDataSignal*>(getConnectableObject(node,name_pin_dst))) {
                    m_link->connect(pin);
                    if (m_link->isConnected(pin)) {
                        return true;
                    } else {
                        error << "Cannot connect " << m_link->getName() << " with " << node->getName();
                    }
                } else {
                    error << "no pin found with name " << name_pin_dst << " in node " << name_node_dst;
                }
            } else {
                error << "no node found with name " << name_node_dst;
            }
        }
        return false;
    }

private:
    T * m_link;
    const std::string m_xml;
};


static BaseConnectionLoading::SPtr create_connection_loading(core::BaseNode * node, const std::string & key, const std::string & val) {
    if (core::BaseLinkContainer * link = dynamic_cast<core::BaseLinkContainer *>(node)) {
        if (auto res = link->getInputLink(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
        if (auto res = link->getOutputLink(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
        if (auto res = link->getInOutputLink(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
//        if (auto res = link->getOutputSignal(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
        if (auto res = link->getDataListInput(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
//        if (auto res = link->getDataOut(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
    }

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

        for (unsigned i=0;i<l->getInputLinks().size();i++) xml::XMLFactory::save(l->getInputLinks()[i],data);
        for (unsigned i=0;i<l->getDataListInputs().size();i++) xml::XMLFactory::save(l->getDataListInputs()[i],data);
        for (unsigned i=0;i<l->getDataOuts().size();i++) xml::XMLFactory::save(l->getDataOuts()[i],data);
        for (unsigned i=0;i<l->getInOutputLinks().size();i++) xml::XMLFactory::save(l->getInOutputLinks()[i],data);
        for (unsigned i=0;i<l->getOutputLinks().size();i++) xml::XMLFactory::save(l->getOutputLinks()[i],data);
        for (unsigned i=0;i<l->getOutputSignals().size();i++) xml::XMLFactory::save(l->getOutputSignals()[i],data);
//        for (unsigned i=0;i<l->getTasks().size();i++) xml::XMLFactory::save(l->getTasks()[i],data);
    }

    return true;
}


//virtual core::NamedObject * getNamedObject(const std::string & name) override {
//}

core::BaseTaskInput * getTaskObject(core::BaseNode * c,const std::string & name) {
    if (core::TaskContainer * link = dynamic_cast<core::TaskContainer *>(c)) {
        for (unsigned t=0;t<link->getTasks().size();t++) {
            const auto & inputs = link->getTasks()[t]->getPolicy()->get_inputs();

            for (unsigned i=0;i<inputs.size();i++) {
                if (inputs[i]->getName() == name)
                    return inputs[i];
            }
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

