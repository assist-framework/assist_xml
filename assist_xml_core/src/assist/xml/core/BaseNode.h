#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>

namespace assist::xml::BaseNode {

static void save(core::BaseNode * node, core::helper::TreeElement::SPtr parent) {
    core::helper::TreeElement::SPtr data = core::helper::TreeElement::create(node->getClassName());

    if (! node->getTemplateName().empty()) data->setAttribute("template",node->getTemplateName());
    if (! node->getNamespaceName().empty()) data->setAttribute("namespace",node->getNamespaceName());

    for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
        xml::XMLFactory::save(*it,data);
    }

    auto it=node->getConnectableIterator();
    while (!it->end()) {
        xml::XMLFactory::save(it->get(),data);
        it->next();
    }

    parent->insertEndChild(data);
}

static void load(core::BaseNode * node, core::helper::TreeElement::SPtr parent) {
    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "namespace") continue;
        if (it->first == "template") continue;

        if (auto p = node->getParam(it->first).lock()) {
            xml::XMLFactory::load(p,parent);
        } else if (auto n = node->getConnectable(it->first)) {
            xml::XMLFactory::load(n,parent);
        } else {
            std::cerr << node->getClassName() << " has no attribute " << it->first << ". cannot load attribute in node " << node->getName() << std::endl;
        }
    }
}

}

