#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::NodeView {


    void loadFromXml(core::helper::TreeElement::SPtr c) override {
        m_menu.loadFromXml(c);
    }

    void saveToXml(core::helper::TreeElement::SPtr c) override {
        m_menu.saveToXml(c);
    }
    
int res = XMLFactory::add<core::BaseDataContainer>(&save,&load);

}
