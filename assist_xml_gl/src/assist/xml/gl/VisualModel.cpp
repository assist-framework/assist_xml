#include <assist/gl/visual/VisualModel.h>
#include <assist/xml/XMLFactory.h>

namespace assist::gl {

void BaseVisualModel::saveToXml(assist::gl::BaseVisualModel * bvm, core::helper::TreeElement::SPtr currXmlElem) {
    for (auto itdp = glc->getParams().cbegin(); itdp != glc->getParams().cend(); itdp++)
        currXmlElem->setAttribute((*itdp)->getName(), (*itdp)->getValueString());
}

void BaseVisualModel::loadToXml(assist::gl::BaseVisualModel * bvm, core::helper::TreeElement::SPtr currXmlElem) {
    // // for each attribute in xmlElem, find corresponding parameter and set its value
    //     // for (auto& attr : xmlElem->attributes()) {
    //     //     // find parameter with matching name and update it
    //     //     for (auto param : model->getParams()) {
    //     //         if (param->getName() == attr.first) {
    //     //             param->setValueFromString(attr.second);
    //     //             break;
    //     //         }
    //     //     }
    //     // }
}




int visualModelRegistration = xml::XMLFactory::add<BaseVisualModel>(saveToXml, loadToXml);


} 
