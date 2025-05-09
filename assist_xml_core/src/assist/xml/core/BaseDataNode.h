#pragma once

#include <assist/core/model/BaseData.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseDataNode {

static void save_value(core::BaseDataNode * c, core::helper::TreeElement::SPtr parent) {
    std::cout << "SAVE DATA : " << c->getName() << std::endl;

    std::vector<core::BaseConnectable *> input;
    c->getInputs(input);

    std::cout << "INPUT SIZE : " << input.size() << std::endl;
    if (input.size()) {
        std::string path;
        for (unsigned i=0;i<input.size();i++) {
            path+=input[i]->getPath();

            std::cout << "PATH : " << input[i]->getPath() << std::endl;
        }
        parent->setAttribute("value",path);
    } else if (c->hasFlag(core::BaseDataNode::SAVE_XML)) {
        std::cout << "SAVE_XML : " << c->getLoadedStringValue() << std::endl;
        parent->setAttribute("value",c->getLoadedStringValue());
    } else {
        std::cout << "ELSE : " << std::endl;
        if (c->hasFlag(core::BaseDataNode::NO_SAVE)) return;
        std::cout << "ELSE nosave : " << std::endl;
        if (c->getNbModification() == 0) return;
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return;
        std::cout << "DEFAULT VALUE : " << value << std::endl;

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
        xml::XMLFactory::save(*it,data);
    }

    parent->insertEndChild(data);
}

static void load(core::BaseDataNode * data, core::helper::TreeElement::SPtr parent) {
    // for (auto it=c->getParams().cbegin();it!=c->getParams().cend();it++) {
    //     xml::XMLFactory::load(*it,parent);
    // }

    // if (parent->Attribute("value")) {
    //     std::string value(parent->Attribute("value"));
    //     c->setValueString(value.c_str());
    // }

    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "namespace") continue;
        if (it->first == "template") continue;

        if (it->first == "value") {
            std::string value(parent->Attribute("value"));
            data->setValueString(value.c_str());
        } else if (auto p = data->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else if (auto n = data->getConnectable(it->first)) {
            xml::XMLFactory::load(n,parent);
        } else {
            std::cerr << data->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << data->getName() << std::endl;
        }
    }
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

}

