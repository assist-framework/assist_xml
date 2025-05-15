#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/sofaplugin/AssistSofaObject.h>
#include <assist/xml/ConnectionLoading.h>
#include <sofa/simulation/SceneCheckMainRegistry.h>
#include <assist/xml/SofaParamsWrapper.h>

namespace assist::xml {

class LoadedSofaValue : public core::InternalData {
public:

    LoadedSofaValue(core::helper::TreeElement::SPtr p)
    : m_saved(p) {}

    core::helper::TreeElement::SPtr getLoaded() { return m_saved; }

private:
    core::helper::TreeElement::SPtr m_saved;
};

void load_sofa_object(sofa::simulation::Node * node,core::helper::TreeElement::SPtr parent) {
    if (parent->Value() == "Node") {
        sofa::core::objectmodel::BaseObjectDescription desc;
        for (auto it = parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
            desc.setAttribute(it->first,it->second);
        }

//        auto new_node = sofa::core::objectmodel::New<sofa::simulation::graph::DAGNode>();
        auto new_node = sofaplugin::AssistNode::SPtr(new sofaplugin::AssistNode());
        new_node->parse(&desc);
        new_node->internalData().create<LoadedSofaValue>(parent);
        node->addChild(new_node);


        for (auto it=parent->childs().cbegin();it!=parent->childs().cend();it++) {
            load_sofa_object(new_node.get(),*it);
        }
    } else {
        sofa::core::objectmodel::BaseObjectDescription desc_create;
        desc_create.setAttribute("type",parent->Value());
        for (auto it = parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
            if (!it->second.empty() && it->second[0] == ConnectionLoading::linkStr()[0]) continue;

            desc_create.setAttribute(it->first,it->second);
        }

        //it's important to provide the desc in the factory since obj->parse in sofa does not work properly
        auto object = sofa::core::ObjectFactory::getInstance()->createObject(node,&desc_create);
        if (object) {
            auto assist = sofaplugin::BaseAssistSofaObject::toAssist(object);
            assist->internalData().create<LoadedSofaValue>(parent);

            for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
                auto connections=ConnectionLoading::splitLinks(it->second);
                if (!connections.empty()) {
                    for (unsigned i=0;i<connections.size();i++) {
//                        std::cout << "C["<<connections[i] << "]" << std::endl;
                        SofaConnectionLoading::SPtr l(new SofaConnectionLoading(object.get()));
                        if (l->parse(it->first,connections[i])) ConnectionLoading::add(l);
                        else std::cerr << "Cannot parse connection " << parent->Value() << " : " << it->first << "=\"" << connections[i] << "\"" << std::endl;
                    }
                }
            }
        }
    }
}

bool load(sofaplugin::SofaRoot * root,core::helper::TreeElement::SPtr parent) {
    sofa::core::objectmodel::BaseObjectDescription desc;
    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "namespace") continue;
        if (it->first == "template") continue;

        if (auto p = root->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else if (auto n = root->getConnectable(it->first)) {
            xml::XMLFactory::load(n,parent);
        } else {
            desc.setAttribute(it->first,it->second);
            //std::cerr << root->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << root->getName() << std::endl;
        }
    }
    root->getSofaObject()->parse(&desc);

    for (auto it=parent->childs().cbegin();it!=parent->childs().cend();it++) {
        load_sofa_object(root->getSofaObject(),*it);
    }

    return false;
}

void save_object(sofa::core::objectmodel::BaseObject * object,core::helper::TreeElement::SPtr root) {
    if (object->getClassName() == "RequiredPlugin") return;

    auto assist = sofaplugin::BaseAssistSofaObject::toAssist(object);
    core::helper::TreeElement::SPtr elm;

    if (auto loaded = assist->internalData().get<LoadedSofaValue>()) {
        elm = loaded->getLoaded();
    } else {
        elm = core::helper::TreeElement::create(object->getClassName());
    }

    for (auto it=object->getDataFields().cbegin();it!=object->getDataFields().cend();it++) {
        sofa::core::objectmodel::BaseData* data = *it;
        auto wrapper = assist->getWrapper(data).lock();
        if (!wrapper) continue;
        if (wrapper->getInLinked() == NULL) continue;


        xml::XMLFactory::save(wrapper.get(),elm);
//        elm->setAttribute(data->getName(),
//                          ConnectionLoading::getPath(wrapper->getInLinked()));

//        data->getFlag()

//        if (data->getDefaultValueString() == data->getValueString()) continue;
//        if (data->getCounter() == 0) continue;

    }

    root->insertEndChild(elm);
}

void save_node(sofa::simulation::Node * node,core::helper::TreeElement::SPtr root) {
    if (node == NULL) return;

    for (unsigned i=0;i<node->object.size();i++) {
        save_object(node->object[i].get(),root);
    }

    for (unsigned i=0;i<node->child.size();i++) {
        core::helper::TreeElement::SPtr sub_node = core::helper::TreeElement::create("Node");

        //restore xml attributes
        if (auto assist = sofa::core::objectmodel::SPtr_dynamic_cast<sofaplugin::AssistNode>(node->child[i])) {
            if (auto loaded = assist->internalData().get<LoadedSofaValue>()) {
                for (auto it=loaded->getLoaded()->attributes().cbegin();it!=loaded->getLoaded()->attributes().cend();it++) {
                    sub_node->setAttribute(it->first,it->second);
                }
            }
        }

        save_node(node->child[i].get(),sub_node);
        root->insertEndChild(sub_node);
    }
}


bool save(sofaplugin::SofaRoot * node,core::helper::TreeElement::SPtr root) {
    root->insertEndChild(core::helper::NewLineTreeElement::create());
    core::helper::TreeElement::SPtr sofa = core::helper::TreeElement::create("SofaRoot");

    for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
        xml::XMLFactory::save(*it,sofa);
    }

    auto it=node->getConnectableIterator();
    while (!it->end()) {
        xml::XMLFactory::save(it->get(),sofa);
        it->next();
    }

    save_node(node->getSofaObject(),sofa);

    root->insertEndChild(sofa);
    root->insertEndChild(core::helper::NewLineTreeElement::create());

    return true;
}

}
