#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseDataNode {

static void save_value(core::BaseDataNode * c, core::helper::TreeElement::SPtr parent) {
    if (c->hasFlag(core::BaseDataNode::SAVE_XML)) {
        parent->setAttribute("value",c->getLoadedStringValue());
    } else {
        if (c->hasFlag(core::BaseDataNode::NO_SAVE)) return;
        if (c->getNbModification() == 0) return;
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return;

        parent->setAttribute("value",value);
    }
}

static void save(core::BaseDataNode * c, core::helper::TreeElement::SPtr parent) {
    // component->setAttribute(c->getName(), value);
    core::helper::TreeElement::SPtr data = core::helper::TreeElement::create(c->getClassName());

    if (! c->getTemplateName().empty()) data->setAttribute("template",c->getTemplateName());
    if (! c->getNamespaceName().empty()) data->setAttribute("namespace",c->getNamespaceName());

    save_value(c,data);
    for (auto it=c->getParams().cbegin();it!=c->getParams().cend();it++) {
        xml::XMLFactory::getRoot()->save((*it).get(),typeid(*(*it).get()),data);
    }

    parent->insertEndChild(data);
}

static void load(core::BaseDataNode * c, core::helper::TreeElement::SPtr parent) {
    std::cout << "LOAD DATA " << core::helper::NameDecoder::decodeFullName(c->getDataTypeInfo()) << std::endl;


}


// void load_value(helper::TreeElement::SPtr e) {
//     m_loaded = e;

//     if (e->Attribute("value")) {
//         std::stringstream ss(e->Attribute("value"));
//         ss >> this->beginEdit();
//         endEdit();
//     } if (e->childs().size() == 1) {
//         if (e->childs()[0]->Value() != "Value") {
//             std::cerr << "Error loading of DataNode can only have one child named Value " << std::endl;
//             return;
//         }
//         if (e->childs()[0]->Attribute("value") == NULL) {
//             std::cerr << "Error loading of Value of DataNode needs one attribute named value " << std::endl;
//             return;
//         }

//         std::stringstream ss(e->childs()[0]->Attribute("value"));
//         ss >> this->beginEdit();
//         endEdit();
//     }
// }

int res = XMLFactory::add<core::BaseDataNode>(&save,&load);

}

