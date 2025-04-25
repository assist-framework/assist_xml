// #include <assist/core/model/Base.h>
// #include <assist/xml/XMLFactory.h>
// #include <assist/visual/drawing/DataNodeGui.h>

// namespace assist::xml::DataNodeGui {

// void load(visual::DataNodeGui * d, core::helper::TreeElement::SPtr e) {

// }
    
// void save(visual::DataNodeGui * d, core::helper::TreeElement::SPtr e) {
// ////        auto node = getData().lock();
// ////        if (! node) return;

// ////        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
// ////            if ((*it)->internalData().has<ParamExportIn>()) {
// ////                auto child = core::helper::TreeElement::create("ParamExportIn");
// ////                child->setAttribute("name",(*it)->getName());
// ////                e->insertEndChild(child);
// ////            }

// ////            if ((*it)->internalData().has<ParamExportOut>()) {
// ////                auto child = core::helper::TreeElement::create("ParamExportOut");
// ////                child->setAttribute("name",(*it)->getName());
// ////                e->insertEndChild(child);
// ////            }

// ////            if ((*it)->internalData().has<LinkHideIn>()) {
// ////                auto child = core::helper::TreeElement::create("LinkHideIn");
// ////                child->setAttribute("name",(*it)->getName());
// ////                e->insertEndChild(child);
// ////            }

// ////            if ((*it)->internalData().has<LinkHideOut>()) {
// ////                auto child = core::helper::TreeElement::create("LinkHideOut");
// ////                child->setAttribute("name",(*it)->getName());
// ////                e->insertEndChild(child);
// ////            }
// ////        }
// }
    
// // int res = XMLFactory::add<visual::DataNodeGui>(&save,&load);

// }
