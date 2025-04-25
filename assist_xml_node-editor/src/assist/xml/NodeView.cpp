#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/NodeView.h>

namespace assist::xml::NodeView {

void load(visual::NodeView * v, core::helper::TreeElement::SPtr c) {
//    m_menu.loadFromXml(c);
}

void save(visual::NodeView * v,core::helper::TreeElement::SPtr c) {
//    m_menu.saveToXml(c);
    for (auto itd=v->getParams().cbegin();itd!=v->getParams().cend();itd++) {
        auto d = (*itd);
        c->setAttribute(d->getName(), d->getValueString());
    }

    xml::XMLFactory::getRoot()->save(v->getMenu(),typeid(*v->getMenu()),c);
}
    
int res = XMLFactory::add<visual::NodeView>(&save,&load);

}
