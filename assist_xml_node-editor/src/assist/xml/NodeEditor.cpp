//#include <assist/core/model/Base.h>
//#include <assist/xml/XMLFactory.h>

//namespace assist::xml::NodeEditor {


//    void loadTagColor(core::helper::TreeElement::SPtr c) {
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
//    }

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
//    }

//    void loadFromXml(core::helper::TreeElement::SPtr c) {
//        update();
//        for (auto it=c->childs().cbegin();it!=c->childs().cend();it++) {
//            if (c->Value() == "TagColor") loadTagColor(c);
//        }

//        for (auto it=c->childs().cbegin();it!=c->childs().cend();it++) {
//            core::helper::TreeElement::SPtr e = *it;
//            size_t id;
//            e->getAttribute("id",id);

//            if (e->Value() == std::string("TagColor"))  continue;


//#ifdef ASSIST_COMPATIBILITY
//            if (e->Value() == std::string("Node")) {
//                size_t id;
//                e->getAttribute("id",id);

//                for (unsigned i=0;i<e->childs().size();i++) {
//                    if (e->childs()[i]->Value() == "NodeTaskGui") {
//                        std::cerr << "Warning you are using an old formal for your scene save/reload" << std::endl;
//                        e->childs()[i]->setAttribute("id",id);
//                        loadNode(e->childs()[i]);
////                        return;
//                    } else if (e->childs()[i]->Value() == "DataNodeGui") {
//                        std::cerr << "Warning you are using an old formal for your scene save/reload" << std::endl;
//                        e->childs()[i]->setAttribute("id",id);
//                        loadNode(e->childs()[i]);
////                        return;
//                    } else if (e->childs()[i]->Value() == "Group") {
//                        std::cerr << "Warning you are using an old formal for your scene save/reload" << std::endl;
//                        e->childs()[i]->setAttribute("id",id);
//                        loadNode(e->childs()[i]);
////                        return;
//                    }
//                }
//            }
//#endif
//            loadNode(e);
//        }
//    }

//    void saveToXml(core::helper::TreeElement::SPtr currXmlElem) {
//        core::helper::TreeElement::SPtr context = core::helper::TreeElement::create(getClassName());
////        ctx->internalData().saveToXml(root);
////        node->insertEndChild(root);

////        core::helper::TreeElement::SPtr context = core::helper::TreeElement::create("Context");

//        core::helper::TreeElement::SPtr tagColor = core::helper::TreeElement::create("TagColor");
//        for (auto it=m_tag_color.cbegin();it!=m_tag_color.cend();it++) {
//            core::helper::TreeElement::SPtr t = core::helper::TreeElement::create("Tag");
//            t->setAttribute("tag",it->first);
//            t->setAttribute("color",it->second);
//            tagColor->insertEndChild(t);
//        }
//        if (!tagColor->childs().empty())
//            context->insertEndChild(tagColor);

//        auto ctx = core::Context::getRootContext();
//        //First we export datas
//        for (auto it=ctx->getNodes().cbegin();it!=ctx->getNodes().cend();it++)
//        {
//            auto gui = (*it)->internalData().get<BaseNodeGui>();
//            if (gui == NULL) continue;


//            core::helper::TreeElement::SPtr _elem;
//            if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) {
//                _elem = core::helper::TreeElement::create("DataNode");
////                _elem->setAttribute("className", (*it)->getClassName());
//            } else {
//                _elem = core::helper::TreeElement::create((*it)->getClassName());
//            }

//            if (!(*it)->getTemplateName().empty()) _elem->setAttribute("template", (*it)->getTemplateName());
//            _elem->setAttribute("name", (*it)->getName());

//            gui->saveToXml(_elem);

//            context->insertEndChild(_elem);
//        }

////        for (auto it=ctx->getGroups().cbegin();it!=ctx->getGroups().cend();it++)
////        {
////            core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create("Group");
////            _elem->setAttribute("id", (*it)->getId());
////            saveNodeInternalData((*it)->internalData() ,context,_elem);
////        }

//        currXmlElem->insertEndChild(context);
//    }
    
//int res = XMLFactory::add<core::BaseDataContainer>(&save,&load);

//}
