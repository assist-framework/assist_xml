#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>

namespace assist::xml::BaseNode {



// void TaskNode::load_object(core::helper::TreeElement::SPtr node) {
//     for (auto it=node->attributes().cbegin();it!=node->attributes().cend();it++) {
//         if (it->first == "classname") continue;
//         else if (it->first == "template") continue;
//         else setAttribute(it->first,it->second);
//     }
// }

// void TaskNode::save_object(core::helper::TreeElement::SPtr node) {
//     helper::TreeElement::SPtr component = helper::TreeElement::create(getClassName());

//     if (! getTemplateName().empty()) {
//         component->setAttribute("template", getTemplateName());
//     }

//     if (! getNamespaceName().empty()) {
//         component->setAttribute("namespace", getNamespaceName());
//     }

//     for (auto itd=getParams().cbegin();itd!=getParams().cend();itd++) {
//         (*itd)->save(component);
//         // (*itd)->save_connection(component);
//         //        component->setAttribute(d->getName(), d->getValueString());
//     }

//     //Do input links
//     for (auto itd=getInputLinks().cbegin();itd!=getInputLinks().cend();itd++) {
//         auto d = (*itd);
//         d->save_connection(component);
//     }

//     //Do output links
//     for (auto itd=getOutputLinks().cbegin();itd!=getOutputLinks().cend();itd++) {
//         auto d = (*itd);
//         d->save_connection(component);
//     }

//     //Do output links
//     for (auto itd=getInOutputLinks().cbegin();itd!=getInOutputLinks().cend();itd++) {
//         auto d = (*itd);
//         d->save_connection(component);
//     }

//     //Do signalIn links
//     for (auto itd=getInputSignals().cbegin();itd!=getInputSignals().cend();itd++) {
//         auto d = (*itd);
//         d->save_connection(component);
//     }

//     //Do signalOut links
//     for (auto itd=getOutputSignals().cbegin();itd!=getOutputSignals().cend();itd++) {
//         auto d = (*itd);
//         d->save_connection(component);
//     }

//     //Do datalist links
//     for (auto itd=getDataListInput().cbegin();itd!=getDataListInput().cend();itd++) {
//         auto d = (*itd);
//         d->save_connection(component);
//     }

//     node->insertEndChild(component);
// }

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

    // for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
    //     xml::XMLFactory::load(*it,parent);
    // }

    // auto it=node->getConnectableIterator();
    // while (!it->end()) {
    //     if (parent->Attribute(it->get()->getName().c_str()))
    //         xml::XMLFactory::load(it->get(),parent);
    //     it->next();
    // }
}

int res = XMLFactory::add<core::BaseNode>(&save,&load);

}

