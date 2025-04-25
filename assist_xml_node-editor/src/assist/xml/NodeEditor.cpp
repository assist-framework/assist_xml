#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/NodeEditor.h>

namespace assist::xml::NodeEditor {

class NodeEditorLoading : public core::CreationNotifyer::InternalNotifyer {
public:

    typedef std::shared_ptr<NodeEditorLoading> SPtr;

    NodeEditorLoading(core::helper::TreeElement::SPtr xml)
    : m_loadedXMLElements(xml) {}

    bool has(const std::string & type) override {
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == type) {
                return true;
            }
        }

        return false;
    }

    void clear(const std::string & type) {
        std::vector<core::helper::TreeElement::SPtr> to_remove;
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == type) {
                to_remove.push_back(m_loadedXMLElements->childs()[i]);
            }
        }

        //Delete XML component: avoids saving it twice afterwards
        for (unsigned i=0;i<to_remove.size();i++)
            m_loadedXMLElements->removeChild(to_remove[i]);

    }

    void componentCreated(void * i,const std::type_info & t) override {
        std::cout << "CALL CREATE" << std::endl;
        initFromXML(i,t);
    }

    inline void initFromXML(void * po,const std::type_info & t) {
        // if (m_loadedXMLElements==NULL) return;

        //Find if internal data has already been loaded from view file
        for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
            if (m_loadedXMLElements->childs()[i]->Value() == core::helper::NameDecoder::decodeClassName(t)) {
                // po->m_loadedXMLElements = m_loadedXMLElements->childs()[i];
                xml::XMLFactory::load(po, t, m_loadedXMLElements->childs()[i]);
                m_loadedXMLElements->removeChild(m_loadedXMLElements->childs()[i]);
                return;
            }
        }
    }

    // template<class CLASS>
    // std::shared_ptr<CLASS> get_from_xml() {
    //     size_t hash = typeid(CLASS).hash_code();
    //     auto it = m_internalData.find(hash);
    //     if (it==m_internalData.cend()) {
    //         if (m_loadedXMLElements==NULL) return NULL;

    //         for (unsigned i=0;i<m_loadedXMLElements->childs().size();i++) {
    //             if (m_loadedXMLElements->childs()[i]->Value() == helper::NameDecoder::decodeClassName(typeid(CLASS))) {
    //                 std::shared_ptr<CLASS> ptr = std::shared_ptr<CLASS>(new CLASS());
    //                 m_internalData[hash] = ptr;
    //                 initFromXML(ptr.get());
    //                 return ptr;
    //             }
    //         }

    //         return NULL;
    //     } else return std::dynamic_pointer_cast<CLASS>(it->second);
    // }

    static SPtr create(core::helper::TreeElement::SPtr e) {
        return SPtr(new NodeEditorLoading(e));
    }

private:
    core::helper::TreeElement::SPtr m_loadedXMLElements;
};


void loadTagColor(visual::NodeEditor * ed, core::helper::TreeElement::SPtr c) {
//        for (auto it=c->childs().cbegin();it!=c->childs().cend();it++) {
//            core::helper::TreeElement::SPtr e = *it;

//            if (e->Value() == std::string("Tag")) {
//                std::string tag;
//                Vec4f color;

//                e->getAttribute("tag",tag);
//                e->getAttribute("color",color);

//                m_tag_color[tag] = color;
//            }
//        }
}

void loadNodes(visual::NodeEditor * ed, core::helper::TreeElement::SPtr c) {
    for (auto it=c->childs().cbegin();it!=c->childs().cend();it++) {
        if (! (*it)->Attribute("name")) {
            std::cerr << "Cannot load " << (*it)->Value() << " without name" << std::endl;
            return;
        }

        auto node = assist::core::Context::getRootContext()->getNode((*it)->Attribute("name")).lock();
        if (node == NULL) {
            std::cerr << "Cannot find node with name " << (*it)->Attribute("name") << std::endl;
            return;
        }

    }


}

void loadGroups(visual::NodeEditor * ed, core::helper::TreeElement::SPtr c) {

}


//    core::BaseNode::SPtr findNode(core::helper::TreeElement::SPtr c) {
//        if (! c->Attribute("name")) return NULL;
//        std::string id(c->Attribute("name"));
//        return core::Context::getRootContext()->getNode(id).lock();
//    }

//    void loadNode(core::helper::TreeElement::SPtr c) {
//        core::BaseNode::SPtr n = findNode(c);
//        if (n==NULL) {
//            std::cerr << "Cannot read object type " << c->Value() << std::endl;
//            return;
//        }

//        auto node_gui = NodeGuiFactory::create(n);

//        if (node_gui) node_gui->loadFromXml(c);


////        BaseNodeGui::createAndloadXml(node,c);
////        n->internalData().get_or_create<BaseNodeGui>loadFromXml(c);

////            n->internalData().setXmlElements(e);

////            //Load params
////            std::vector<core::helper::TreeElement::SPtr> toRemove;
////            for (auto itp=e->childs().cbegin();itp!=e->childs().cend();itp++) {
////                if ((*itp)->Value()=="Params") {
////                    std::string name;
////                    (*itp)->getAttribute("name",name);

////                    auto p = n->getParam(name).lock();
////                    if (p) p->internalData().loadFromXml(*itp);

////                    toRemove.push_back(*itp);
////                }
////            }

////            for (unsigned i=0;i<toRemove.size();i++) {
////                e->removeChild(toRemove[i]);
////            }
////        }
////    } else if (e->Value() == std::string("Group")) {
////        auto n = core::Context::getRootContext()->getGroup(id);
////        if (n!=NULL) n->internalData().setXmlElements(e);
////    } else {
////
////    }
// }

void load(visual::NodeEditor * ed, core::helper::TreeElement::SPtr c) {
    ed->clear();
    for (auto it=c->childs().cbegin();it!=c->childs().cend();it++) {
        if ((*it)->Value() == "TagColor") loadTagColor(ed,(*it));
        else if ((*it)->Value() == "Groups") loadGroups(ed,(*it));
        else if ((*it)->Value() == "Nodes") ed->setNotifyer(NodeEditorLoading::create(*it));
        else std::cerr << (*it)->Value() << " not valid in loading NodeEditor" << std::endl;
    }
}

void save(visual::NodeEditor * ed, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto itd=ed->getParams().cbegin();itd!=ed->getParams().cend();itd++) {
        auto d = (*itd);
        currXmlElem->setAttribute(d->getName(), d->getValueString());
    }

    core::helper::TreeElement::SPtr tagColor = core::helper::TreeElement::create("TagColor");
    for (auto it=ed->getTagColors().cbegin();it!=ed->getTagColors().cend();it++) {
       core::helper::TreeElement::SPtr t = core::helper::TreeElement::create("Tag");
       t->setAttribute("tag",it->first);
       t->setAttribute("color",it->second);
       tagColor->insertEndChild(t);
    }
    if (!tagColor->childs().empty())
       currXmlElem->insertEndChild(tagColor);

    auto ctx = core::Context::getRootContext();
    core::helper::TreeElement::SPtr nodegui = core::helper::TreeElement::create("Nodes");
    for (auto it=ctx->getNodes().cbegin();it!=ctx->getNodes().cend();it++) {
        auto gui = (*it)->internalData().get<visual::BaseNodeGui>();
        if (gui == NULL) continue;

        core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create(gui->getClassName());

        _elem->setAttribute("name",(*it)->getName());
        xml::XMLFactory::getRoot()->save(gui.get(),typeid(*gui.get()),_elem);
        nodegui->insertEndChild(_elem);
    }

    if (!nodegui->childs().empty())
        currXmlElem->insertEndChild(nodegui);

    core::helper::TreeElement::SPtr nodegroups = core::helper::TreeElement::create("Groups");
    for (auto it=visual::NodeEditor::getContext()->getGroups().cbegin();it!=visual::NodeEditor::getContext()->getGroups().cend();it++) {
        auto group = (*it);
        core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create((*it)->getClassName());
        // _elem->setAttribute("id", (*it)->getId());
        xml::XMLFactory::getRoot()->save(group.get(),typeid(*group.get()),_elem);
        nodegroups->insertEndChild(_elem);
    }

    if (!nodegroups->childs().empty())
       currXmlElem->insertEndChild(nodegroups);
}

int res = XMLFactory::add<visual::NodeEditor>(&save,&load);

}
