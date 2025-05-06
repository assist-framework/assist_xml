#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/sofaplugin/AssistSofaObject.h>

namespace assist::xml::SofaRoot {

class LoadedSofaValue : public core::InternalData {
public:

    LoadedSofaValue(core::helper::TreeElement::SPtr p)
    : m_saved(p) {}

    core::helper::TreeElement::SPtr getLoaded() { return m_saved; }

private:
    core::helper::TreeElement::SPtr m_saved;
};

void load_sofa_object(sofa::simulation::Node * node,core::helper::TreeElement::SPtr parent) {
    sofa::core::objectmodel::BaseObjectDescription desc;
    for (auto it = parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        desc.setAttribute(it->first,it->second);
    }
    desc.setAttribute("type",parent->Value());

    if (parent->Value() == "Node") {
//        auto new_node = sofa::core::objectmodel::New<sofa::simulation::graph::DAGNode>();
        auto new_node = sofaplugin::AssistNode::SPtr(new sofaplugin::AssistNode());
        new_node->parse(&desc);
        new_node->internalData().create<LoadedSofaValue>(parent);
        node->addChild(new_node);

        for (auto it=parent->childs().cbegin();it!=parent->childs().cend();it++) {
            load_sofa_object(new_node.get(),*it);
        }
    } else {
        auto object = sofa::core::ObjectFactory::getInstance()->createObject(node,&desc);
        if (object) {
            object->parse(&desc);
            auto assist = sofaplugin::BaseAssistSofaObject::toAssist(object);
            assist->internalData().create<LoadedSofaValue>(parent);
//            object->init();
        }
    }
}

void load(sofaplugin::SofaRoot * root,core::helper::TreeElement::SPtr parent) {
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

    root->getSofaObject()->init(sofa::core::execparams::defaultInstance());
    root->getSofaObject()->initialize();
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
        std::cout << data->getName() << " is wrapped" << std::endl;
        if (wrapper->getInLinked() == NULL) continue;

        elm->setAttribute(data->getName(),
                          wrapper->getInLinked()->getPath());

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


void save(sofaplugin::SofaRoot * node,core::helper::TreeElement::SPtr root) {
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
}
    
int res = XMLFactory::add<sofaplugin::SofaRoot>(&save,&load);

}
