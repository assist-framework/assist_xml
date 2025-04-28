#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/drawing/BaseNodeGui.h>

namespace assist::xml::BaseNodeGui {

void save(visual::BaseNodeGui * gui, core::helper::TreeElement::SPtr baseNodeGui) {
    // std::cout << "SAVE " << gui->getClassName() << std::endl;

////        core::InternalDataContainer::InternalDataWithParams::saveToXml(currXmlElem);

////        auto baseNodeGui = core::helper::TreeElement::create(getInternalDataName());

    for (auto itdp = gui->getParams().cbegin(); itdp != gui->getParams().cend(); itdp++)
       baseNodeGui->setAttribute((*itdp)->getName(), (*itdp)->getValueString());

    const auto & p = gui->getContextParams()[""];
    baseNodeGui->setAttribute("position",p.position);
    baseNodeGui->setAttribute("size",p.size);

//    for (auto it=m_params.cbegin();it!=m_params.cend();it++) {
//        if (it->first.empty()) continue;

//        auto view_node = core::helper::TreeElement::create("Param");
//        view_node->setAttribute("context",it->first);
//        view_node->setAttribute("position",it->second.position);
//        view_node->setAttribute("size",it->second.size);
//        baseNodeGui->insertEndChild(view_node);
//    }

//    save_pin_export(baseNodeGui);

////        auto node = getNode().lock();
////        if (node != NULL) {
////            if (node->internalData().has<HideWidget>()) {
////                baseNodeGui->insertEndChild(core::helper::TreeElement::create("HideWidget"));
////            }
////        }
}

//virtual void save_pin_export(core::helper::TreeElement::SPtr ) {}

void load(visual::BaseNodeGui * gui, core::helper::TreeElement::SPtr loadedInternalData) {
    std::cout << "LOAD GUI CALLBACK" << gui->getName() << std::endl;
////        core::InternalDataContainer::InternalDataWithParams::loadFromXml(loadedInternalData);

    for (auto it=loadedInternalData->attributes().cbegin(); it!=loadedInternalData->attributes().cend(); it++) {
        gui->setAttribute(it->first, it->second);
    }

    auto & p = gui->getContextParams()[""];
    loadedInternalData->getAttribute("position",p.position);
    loadedInternalData->getAttribute("size",p.size);

////        auto node = getNode().lock();
////        if (! node) return;

////        for (unsigned i=0;i<loadedInternalData->childs().size();i++) {
////            auto c = loadedInternalData->childs()[i];
////            if (c->Value() == "Param") {
////                std::string cid("");
////                c->getAttribute("context",cid);
////                auto & param = m_params[cid];
////                c->getAttribute("position",param.position);
////                c->getAttribute("size",param.size);
////            } else if (c->Value() == "ParamExportOut") {
////                std::string name;
////                c->getAttribute("name",name);
////                auto p = node->getConnectable(name,"OUTPUT");
////                if (p) p->internalData().get_or_create<ParamExportOut>();
////            } else if (c->Value() == "ParamExportIn") {
////                std::string name;
////                c->getAttribute("name",name);
////                auto p = node->getConnectable(name,"INPUT");
////                if (p) p->internalData().get_or_create<ParamExportIn>();
////            } else if (c->Value() == "LinkHideIn") {
////                std::string name;
////                c->getAttribute("name",name);
////                auto p = node->getConnectable(name,"INPUT");
////                if (p) p->internalData().get_or_create<LinkHideIn>();
////            } else if (c->Value() == "LinkHideIn") {
////                std::string name;
////                c->getAttribute("name",name);
////                auto p = node->getConnectable(name,"OUTPUT");
////                if (p) p->internalData().get_or_create<LinkHideOut>();
////            } else if (c->Value() == "HideWidget") {
////                node->internalData().get_or_create<HideWidget>();
////            }
////        }

}

////    static inline ImRect ImRect_Expanded(const ImRect& rect, float x, float y) {
////        auto result = rect;
////        result.Min.x -= x;
////        result.Min.y -= y;
////        result.Max.x += x;
////        result.Max.y += y;
////        return result;
////    }


int res = XMLFactory::add<visual::BaseNodeGui>(&save,&load);

}
