#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/sofaplugin/AssistSofaObject.h>
#include <assist/xml/ConnectionLoading.h>








#include <sofa/simulation/SceneCheckMainRegistry.h>

//#include <SceneChecking/SceneCheckerVisitor.h>

//namespace sofa::_scenechecking_
//{

//SceneCheckerListener* SceneCheckerListener::getInstance()
//{
//    static SceneCheckerListener sceneLoaderListener;
//    return &sceneLoaderListener;
//}

//void SceneCheckerListener::rightAfterLoadingScene(sofa::simulation::Node::SPtr node, simulation::SceneLoader* sceneLoader)
//{
//    if(node.get())
//    {




namespace assist::xml::SofaRoot {


class SofaConnectionLoading : public BaseConnectionLoading {
public:

    typedef std::shared_ptr<SofaConnectionLoading> SPtr;

    SofaConnectionLoading(sofa::core::objectmodel::BaseObject * node)
    : m_node(node)
    , m_pin(NULL)
    {}

    sofaplugin::SofaParamsWrapper::SPtr getData(const std::string & name) {
        auto it = m_node->getDataAliases().find(name);
        if (it == m_node->getDataAliases().cend()) {
            std::cerr << "Cannot find data " << name << " in " << m_node->getName() << std::endl;
            return NULL;
        }

        auto assistObject = sofaplugin::BaseAssistSofaObject::toAssist(m_node);
        if (!assistObject) {
            std::cerr << "Cannot create assist-sofa object " << std::endl;
            return NULL;
        }

        return assistObject->export_wrapper(it->second);
    }

    bool parse(const std::string & key,const std::string & val) {
        m_pin = getData(key);

        if (m_pin == NULL) {
            std::cerr << "Node " << m_node->getName() << " (" << m_node->getClassName() << ") has no attribute "  << key << std::endl;
            return false;
        }

        m_link = val;
        return true;
    }

    std::string toString() {
        return std::string (" src_pin:") + m_pin->getName() + " dst_pin:" + m_link;
    }


    // static void steal_connections(core::helper::TreeElement::SPtr rootElement,sofa::core::objectmodel::BaseObject::SPtr node) {
    //     std::vector<std::string> toDelete;
    //     for (auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
    //         const std::string & value = it->second;
    //         if (value[0] == core::BaseConnectable::linkStr()[0]) {
    //             SPtr l(new SofaConnectionLoading(node.get()));
    //             if (l->parse(it->first,it->second)) {
    //                 ConnectionLoading::add(l);
    //                 toDelete.push_back(it->first);
    //             } else {
    //                 std::cerr << "Cannot parse connection " << rootElement->Value() << " : " << it->first << "=\"" << it->second << "\"" << std::endl;
    //             }
    //         }
    //     }

    //     for (unsigned i=0;i<toDelete.size();i++) {
    //         rootElement->delAttribute(toDelete[i]);
    //     }
    // }

    bool load() {
         auto n = m_link.find('.');
         if (n==m_link.npos) {
             std::string name_dst = m_link.substr(1);
             auto dst_node = core::Context::getRootContext()->getData(name_dst).lock();
             if (dst_node == NULL) return false;

             if (m_pin->canAddInput(dst_node.get())) {
                 m_pin->addInput(dst_node.get());
                 return true;
             }
         } else {
             std::string name_node_dst = m_link.substr(1,n-1);
             std::string name_pin_dst = m_link.substr(n+1);

             auto dst_node = core::Context::getRootContext()->getNode(name_node_dst).lock();
             if (dst_node == NULL) return false;

             auto c = dst_node->getConnectable(name_pin_dst);
             if (c==NULL) return false;

             if (m_pin->canAddInput(c)) {
                 m_pin->addInput(c);
                return true;
             }
         }

         return false;
    }

private:
   sofa::core::objectmodel::BaseObject * m_node;
   sofaplugin::SofaParamsWrapper::SPtr m_pin;
   std::string m_link;

};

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
            if (!it->second.empty() && it->second[0] == core::BaseConnectable::linkStr()[0]) continue;

            desc_create.setAttribute(it->first,it->second);
        }

        //it's important to provide the desc in the factory since obj->parse in sofa does not work properly
        auto object = sofa::core::ObjectFactory::getInstance()->createObject(node,&desc_create);
        if (object) {
            auto assist = sofaplugin::BaseAssistSofaObject::toAssist(object);
            assist->internalData().create<LoadedSofaValue>(parent);

            // SofaConnectionLoading::steal_connections(parent,object);
            for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
                const std::string & value = it->second;
                if (!it->second.empty() && value[0] == core::BaseConnectable::linkStr()[0]) {
                    SofaConnectionLoading::SPtr l(new SofaConnectionLoading(object.get()));
                    if (l->parse(it->first,it->second)) ConnectionLoading::add(l);
                    else std::cerr << "Cannot parse connection " << parent->Value() << " : " << it->first << "=\"" << it->second << "\"" << std::endl;
                }
            }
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
