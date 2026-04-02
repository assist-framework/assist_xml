#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/model/nodes/BlockNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/core/model/Context.h>
#include <assist/xml/XML_BaseLocalTasks.h>
#include <assist/xml/XML_Container.h>

namespace assist::xml {

namespace XML_BaseNode {

    static std::map<std::string,std::set<std::string> > get_avail_template_namespace(const std::string & classname) {
        std::map<std::string,std::set<std::string> > res;
        for (auto it=core::ObjectFactory::getFactories().cbegin();it!=core::ObjectFactory::getFactories().cend();it++) {
            for (auto it_entry=it->second->iterator();! it_entry->end();it_entry->next()) {
                if (classname == it_entry->getEntry()->getClassName()) {
                    res[it_entry->getEntry()->getTemplateName()].insert(it_entry->getEntry()->getNamespaceName());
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
                data->addAttribute("namespace",node->getNamespaceName())->bind(node);
            } //else no need to save namespace
        } else {
            auto it = avail_namespace.find(node->getNamespaceName());

            if (it==avail_namespace.cend()) {
                std::cerr << "Cannot find namespace at run time " << node->getClassName() << " has namespace " << node->getNamespaceName() << " but factory has not this namespace " << std::endl;
            }

            data->addAttribute("namespace",node->getNamespaceName())->bind(node);
        }
    }

    static void save_template_namespace(core::BaseNode * node, TreeElement * data) {
        auto avail_templates_namespace = get_avail_template_namespace(node->getClassName());

        if (avail_templates_namespace.size() == 1) {
            auto template_fac = avail_templates_namespace.cbegin()->first;

            if (node->getTemplateName() != template_fac) {
                std::cerr << "Cannot find template at run time " << node->getClassName() << " has template " << node->getTemplateName() << " but factory has only one template " << template_fac << std::endl;
                data->addAttribute("template",node->getTemplateName())->bind(node);
                data->addAttribute("namespace",node->getNamespaceName())->bind(node);
            } else {
                //no need to save template
                save_namespace(node,data,avail_templates_namespace.cbegin()->second);
            }
        } else {
            auto it = avail_templates_namespace.find(node->getTemplateName());

            data->addAttribute("template",node->getTemplateName())->bind(node);
            if (it==avail_templates_namespace.cend()) {
                std::cerr << "Cannot find template at run time " << node->getClassName() << " has template " << node->getTemplateName() << " but factory has not this template " << std::endl;
                data->addAttribute("namespace",node->getNamespaceName())->bind(node);
            } else {
                save_namespace(node,data,it->second);
            }
        }
    }

    static bool save(core::BaseNode * node, TreeElement * parent) {
        save_template_namespace(node,parent);

        if (auto pc = dynamic_cast<core::ParamsContainer*>(node)) {
            XML_ParamsContainer::save(pc,parent);
        }

        if (auto lc = dynamic_cast<core::BaseLinkContainer*>(node)) {
            XML_BaseLinkContainer::save(lc,parent);
        }

        if (auto tc = dynamic_cast<core::TaskContainer*>(node)) {
            XML_TaskContainer::save(tc,parent);
        }

        parent->bind(node);
        return true;
    }


    static bool load(core::BaseNode * node, TreeElement * parent) {
        if (auto a = parent->Attribute("namespace")) a->bind(node);
        if (auto a = parent->Attribute("template")) a->bind(node);

        if (auto pc = dynamic_cast<core::ParamsContainer*>(node)) {
            XML_ParamsContainer::load(pc,parent);
        }

        if (auto lc = dynamic_cast<core::BaseLinkContainer*>(node)) {
            XML_BaseLinkContainer::load(lc,parent);
        }

        if (auto tc = dynamic_cast<core::TaskContainer*>(node)) {
            XML_TaskContainer::load(tc,parent);
        }

        for (auto attr : parent->attributes()) {
            std::cerr << "[XMLLoader] " << node->getClassName() << " has no attribute " << attr->Value() << " cannot load attribute in node " << node->getName() << std::endl;
        }

        parent->bind(node);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseNode>(&load);
        XMLSaveFactory::add<core::BaseNode>(&save);
    }
}




//namespace XML_TaskNode {

//   static bool save(core::TaskNode * node, TreeElement * parent) {
//       XML_BaseNode::save(node,parent);
//       for (unsigned i=0;i<node->getTasks().size();i++) {
//           XML_BaseLocalTask::save(node->getTasks()[i],parent);
//       }
//       return true;
//   }

//   static bool load(core::TaskNode * node, TreeElement * parent) {
//       XML_BaseNode::load(node,parent);

////       for (unsigned i=0;i<node->getTasks().size();i++) {
////           XML_BaseLocalTask::load(node->getTasks()[i],parent);
////       }
//       return true;
//   }

//   static void initPlugin(void) __attribute__((constructor));
//   static void initPlugin(void) {
//       XMLLoadFactory::add<core::TaskNode>(&load);
//       XMLSaveFactory::add<core::TaskNode>(&save);
//   }
//}


namespace XML_BlockNode {

    static bool save(core::BlockNode * node, TreeElement * parent) {
        XML_BaseNode::save(node, parent);
        
        for(auto input : node->inputProxies()) {
            XMLSaveFactory::invoke(input, parent);
        }

         for(auto output : node->outputProxies()) {
            XMLSaveFactory::invoke(output, parent);
         }

        return true;
    }

    static bool load(core::BlockNode * node, TreeElement * parent) {
        XML_BaseNode::load(node, parent);

        for(auto input : node->inputProxies()) {
            XMLLoadFactory::invoke(input, parent);
        }
        for(auto output : node->outputProxies()) {
            XMLLoadFactory::invoke(output, parent);
        }

        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BlockNode>(&load);
        XMLSaveFactory::add<core::BlockNode>(&save);
    }
}


namespace XML_SimpleTaskNode {

    bool save(core::SimpleTaskNode* c, TreeElement * component) {
        return xml::XML_BaseNode::save(c,component);
    }

    bool load(core::SimpleTaskNode * c, TreeElement * component) {
        return xml::XML_BaseNode::load(c,component);
    }

   static void initPlugin(void) __attribute__((constructor));
   static void initPlugin(void) {
       XMLLoadFactory::add<core::SimpleTaskNode>(&load);
       XMLSaveFactory::add<core::SimpleTaskNode>(&save);
   }

}

}

