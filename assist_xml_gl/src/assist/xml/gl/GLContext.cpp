#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/core/type/Vec.h>
#include <assist/gl/visual/VisualFactory.h>
#include <assist/core/Context.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>
#include <assist/gl/interaction/BaseInteraction.h>
#include <assist/gl/interaction/InteractionFactory.h>
#include <assist/xml/XMLFactory.h>


namespace assist::gl {

void loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) {
    for (auto it=loadedInternalData->attributes().cbegin(); it!=loadedInternalData->attributes().cend(); it++) {
        this->setAttribute(it->first, it->second);
    }

    for (auto it=loadedInternalData->childs().cbegin();it!=loadedInternalData->childs().cend();it++) {
        if (! (*it)->Attribute("name")) {
            std::cerr << "Cannot load a visual model without id" << std::endl;
            continue;
        }

        std::string id = (*it)->Attribute("name");
        auto node = core::Context::getRootContext()->getNode(id).lock();
        if (node == NULL) {
            std::cerr << "Cannot create visual model with id " << id << std::endl;
            continue;
        }

        BaseVisualModel::SPtr vm = VisualFactory::create(node);
        if (vm == NULL) {
            std::cerr << "Cannot create visual for type " << node->getClassName() << std::endl;
            continue;
        }

        vm->loadFromXml(*it);

        node->internalData().set<BaseVisualModel>(vm);
    }
}

void saveToXml(core::helper::TreeElement::SPtr currXmlElem) {
    core::helper::TreeElement::SPtr internalDataXml = core::helper::TreeElement::create(this->getClassName());

    for (auto itdp = this->getParams().cbegin(); itdp != this->getParams().cend(); itdp++)
        internalDataXml->setAttribute((*itdp)->getName(), (*itdp)->getValueString());

    for (auto it=core::Context::getRootContext()->getNodes().cbegin();it!=core::Context::getRootContext()->getNodes().cend();it++) {
        auto vm = (*it)->internalData().get<BaseVisualModel>();
        if (vm == NULL) continue;

        core::helper::TreeElement::SPtr _elem;

        if (std::dynamic_pointer_cast<core::BaseDataNode>(*it)) {
            _elem = core::helper::TreeElement::create("DataNode");
            _elem->setAttribute("className", (*it)->getClassName());
        } else {
            _elem = core::helper::TreeElement::create((*it)->getClassName());
        }

        _elem->setAttribute("name", (*it)->getName());
        if (!(*it)->getTemplateName().empty()) _elem->setAttribute("template", (*it)->getTemplateName());

        vm->saveToXml(_elem);

        internalDataXml->insertEndChild(_elem);
    }

    currXmlElem->insertEndChild(internalDataXml);
}

void saveGLContext(GLContext* context, core::helper::TreeElement::SPtr xmlElem) {
    context->saveToXml(xmlElem);
}

void loadGLContext(GLContext* context, core::helper::TreeElement::SPtr xmlElem) {
    context->loadFromXml(xmlElem);
}


int glContextRegistration = xml::XMLFactory::add<GLContext>(saveGLContext, loadGLContext);



}
