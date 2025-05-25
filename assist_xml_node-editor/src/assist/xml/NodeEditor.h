#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/NodeEditor.h>

namespace assist::xml {

void loadTagColor(visual::NodeEditor * ed, TreeElement::SPtr c) {
    std::string tag;
    Vec4f color;

    c->getAttribute("tag",tag);
    c->getAttribute("color",color);

    ed->setTagColors(tag,color);
}

void loadGroup(visual::NodeEditor * ed, TreeElement::SPtr c) {
    visual::GroupNodeGui::SPtr group = ed->createGroup();
    xml::XMLFactory::load(group,c);
}


//    core::BaseNode::SPtr findNode(TreeElement::SPtr c) {
//        if (! c->Attribute("name")) return NULL;
//        std::string id(c->Attribute("name"));
//        return core::Context::getRootContext()->getNode(id).lock();
//    }

//    void loadNode(TreeElement::SPtr c) {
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
////            std::vector<TreeElement::SPtr> toRemove;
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

bool load(visual::NodeEditor * ed, TreeElement::SPtr c) {
    ed->clear();
    for (auto it=c->childs().cbegin();it!=c->childs().cend();it++) {
        if ((*it)->Value() == "Tag") loadTagColor(ed,(*it));
        else if ((*it)->Value() == "Group") loadGroup(ed,(*it));
        else std::cerr << (*it)->Value() << " not valid in loading NodeEditor" << std::endl;
    }

    return true;
}

bool save(visual::NodeEditor * ed, TreeElement::SPtr currXmlElem) {
    for (auto itd=ed->getParams().cbegin();itd!=ed->getParams().cend();itd++) {
        auto d = (*itd);
        currXmlElem->setAttribute(d->getName(), d->getValueString());
    }

    for (auto it=ed->getTagColors().cbegin();it!=ed->getTagColors().cend();it++) {
        TreeElement::SPtr t = TreeElement::create("Tag");
        t->setAttribute("tag",it->first);
        t->setAttribute("color",it->second);
        currXmlElem->insertEndChild(t);
    }

    for (auto it=visual::NodeEditor::getContext()->getGroups().cbegin();it!=visual::NodeEditor::getContext()->getGroups().cend();it++) {
        auto group = (*it);
        TreeElement::SPtr _elem = TreeElement::create("Group");
        // TreeElement::SPtr _elem = TreeElement::create((*it)->getClassName());
        // _elem->setAttribute("id", (*it)->getId());
        xml::XMLFactory::save(group,_elem);
        currXmlElem->insertEndChild(_elem);
    }

    return true;
}

}
