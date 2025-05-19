#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/SofaRoot.h>
#include <assist/sofaplugin/AssistSofaObject.h>
#include <assist/xml/ConnectionLoading.h>
#include <sofa/simulation/SceneCheckMainRegistry.h>
#include <assist/xml/SofaParamsWrapper.h>
#include <assist/xml/SofaRoot.h>

namespace assist::xml {

bool load(sofaplugin::BaseAssistSofaObject * object,core::helper::TreeElement::SPtr parent) {
    object->internalData().create<LoadedSofaValue>(parent);

    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        auto connections=ConnectionLoading::splitLinks(it->second);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
//                        std::cout << "C["<<connections[i] << "]" << std::endl;
                SofaConnectionLoading::SPtr l(new SofaConnectionLoading(object->getSofa()));
                if (l->parse(it->first,connections[i])) ConnectionLoading::add(l);
                else std::cerr << "Cannot parse connection " << parent->Value() << " : " << it->first << "=\"" << connections[i] << "\"" << std::endl;
            }
        }
    }

    return true;
}

bool save(sofaplugin::BaseAssistSofaObject * object,core::helper::TreeElement::SPtr root) {
    if (object->getSofa()->getClassName() == "RequiredPlugin") return true;

    core::helper::TreeElement::SPtr elm;

    if (auto loaded = object->internalData().get<LoadedSofaValue>()) {
        elm = loaded->getLoaded();
    } else {
        //This means that the component was create from sofa ==> no need to save
        return false;
    }

    for (auto it=object->getDataFields().cbegin();it!=object->getDataFields().cend();it++) {
        sofa::core::objectmodel::BaseData* data = *it;
        auto wrapper = object->getWrapper(data).lock();
        if (!wrapper) continue;
        if (wrapper->getInLinked() == NULL) continue;


        xml::XMLFactory::save(wrapper.get(),elm);
//        elm->setAttribute(data->getName(),
//                          ConnectionLoading::getPath(wrapper->getInLinked()));

//        data->getFlag()

//        if (data->getDefaultValueString() == data->getValueString()) continue;
//        if (data->getCounter() == 0) continue;

    }

    for (auto it=object->getParams().cbegin();it!=object->getParams().cend();it++) {
        xml::XMLFactory::save(*it,elm);
    }

    auto it=object->getConnectableIterator();
    while (!it->end()) {
        xml::XMLFactory::save(it->get(),elm);
        it->next();
    }

    root->insertEndChild(elm);

    return true;
}

}

