#include <assist/gl/visual/VisualModel.h>
#include <assist/xml/XMLFactory.h>

namespace assist::gl {

void BaseVisualModel::saveToXml(core::helper::TreeElement::SPtr currXmlElem) {
    for (auto itdp = this->getParams().cbegin(); itdp != this->getParams().cend(); itdp++)
        currXmlElem->setAttribute((*itdp)->getName(), (*itdp)->getValueString());
}

// standalone save function for XMLFactory registration
void saveVisualModel(BaseVisualModel* model, core::helper::TreeElement::SPtr xmlElem) {
    model->saveToXml(xmlElem);
}

void loadVisualModel(BaseVisualModel* model, core::helper::TreeElement::SPtr xmlElem) {
    // // for each attribute in xmlElem, find corresponding parameter and set its value
    // for (auto& attr : xmlElem->attributes()) {
    //     // find parameter with matching name and update it
    //     for (auto param : model->getParams()) {
    //         if (param->getName() == attr.first) {
    //             param->setValueFromString(attr.second);
    //             break;
    //         }
    //     }
    // }
}


int visualModelRegistration = xml::XMLFactory::add<BaseVisualModel>(saveVisualModel, loadVisualModel);


} 
