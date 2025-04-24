#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/visual/

namespace assist::xml::GLRenderingFrame {


    void saveToXml(core::helper::TreeElement::SPtr e) {
#if 0
        m_menu.saveToXml(e)    ;

        auto menu = core::helper::TreeElement::create("Camera");
        auto camera = getCamera();
        auto interaction = getInteraction();

        if (camera) {
            auto c = core::helper::TreeElement::create("Camera");
            c->setAttribute("className",camera->getClassName());
            c->setAttribute("id",camera->getCameraId());
            c->setAttribute("dynamic",m_local_camera!=NULL);

            auto params=m_camera->getCameraParams();
            for (unsigned i=0;i<params->size();i++) {
                auto param = params->get(i);
                param->save(c);
            }

            menu->insertEndChild(c);
        }
        if (interaction) {
            auto c = core::helper::TreeElement::create("Interaction");
            c->setAttribute("className", interaction->getClassName());
            c->setAttribute("id",interaction->getInteractionId());
            c->setAttribute("dynamic",m_local_interaction!=NULL);

            for (auto it=interaction->getInteractionParams().cbegin();it!=interaction->getInteractionParams().cend();it++) {
                (*it)->save(c);
            }

            menu->insertEndChild(c);
        }

        if (menu->attributes().size() || menu->childs().size())
            e->insertEndChild(menu);
#endif
    }


    void loadFromXml(core::helper::TreeElement::SPtr menu) {
        m_menu.loadFromXml(menu)    ;

        for (unsigned i=0;i<menu->childs().size();i++) {
            auto xml = menu->childs()[i];

            if (xml->Value() == "Camera") {
                bool dynamic;
                xml->getAttribute("dynamic",dynamic);

                if (dynamic) {
                    std::string className;
                    xml->getAttribute("className",className);
                    m_local_camera = CameraFactory::create(className);
                    m_camera = m_local_camera.get();
                } else {
                    size_t id;
                    xml->getAttribute("id",id);

                    for (auto it = GLContext::getGlContext()->getAvailCamera().cbegin();it!=GLContext::getGlContext()->getAvailCamera().cend(); it++) {
                        if ((*it)->getCameraId() == id) {
                            m_camera = (*it);
                        }
                    }
                }

                if (m_camera == NULL) {
                    std::cerr << "Cannot load or create camera" << std::endl;
                    return;
                }

                auto params=m_camera->getCameraParams();
                for (unsigned i=0;i<params->size();i++) {
                    auto param = params->get(i);
                    if (! xml->Attribute(param->getName())) continue;

                    std::string p;
                    xml->getAttribute(param->getName(),p);
                    param->setValueString(p.c_str());
                }
            } else if (xml->Value() == "Interaction") {
                bool dynamic;
                xml->getAttribute("dynamic",dynamic);

                if (dynamic) {
                    std::string className;
                    xml->getAttribute("className",className);
                    m_local_interaction = InteractionFactory::create(className);
                    m_interaction = m_local_interaction.get();
                } else {
                    size_t id;
                    xml->getAttribute("id",id);

                    for (auto it = GLContext::getGlContext()->getAvailInteraction().cbegin();it!=GLContext::getGlContext()->getAvailInteraction().cend(); it++) {
                        if ((*it)->getInteractionId() == id) {
                            m_interaction = (*it);
                        }
                    }
                }

                if (m_interaction == NULL) {
                    std::cerr << "Cannot load or create interaction" << std::endl;
                    return;
                }

                for (auto it=m_interaction->getInteractionParams().cbegin();it!=m_interaction->getInteractionParams().cend();it++) {
                    if (! xml->Attribute((*it)->getName())) continue;

                    std::string p;
                    xml->getAttribute((*it)->getName(),p);
                    (*it)->setValueString(p.c_str());
                }
            }
        }

//        }

        if (m_camera)
            m_camera->resetCamera();
    }  

int res = XMLFactory::add<core::BaseMenuGL>(&save,&load);

}
