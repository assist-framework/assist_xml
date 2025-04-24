#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::SofaCustomGui {
     

    void loadFromXml(core::helper::TreeElement::SPtr sofa_menu) override {
        if (sofa_menu->Attribute("flags")) {
            auto flags = getGLRenderingFrame()->getDisplayFlag();
            auto sofa_flag = flags.get_or_create<SofaDisplayFlag>().get();

            std::string flag;
            sofa_menu->getAttribute("flags",flag);

            std::stringstream ss_flags(flag);
            ss_flags >> *sofa_flag;
        }

        if (sofa_menu->Attribute("height")) {
            sofa_menu->getAttribute("height",m_height);
        }
    }

    void saveToXml(core::helper::TreeElement::SPtr menu) override {
        auto sofa_menu = core::helper::TreeElement::create("SofaCustomGui");
        std::stringstream ss_flags;

        auto flags = getGLRenderingFrame()->getDisplayFlag();
        auto sofa_flag = flags.get_or_create<SofaDisplayFlag>().get();
        ss_flags << *sofa_flag;

        sofa_menu->setAttribute("flags",ss_flags.str());
        sofa_menu->setAttribute("height",m_height);

        menu->insertEndChild(sofa_menu);
    }


    
int res = XMLFactory::add<core::BaseDataContainer>(&save,&load);

}
