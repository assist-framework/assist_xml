#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/sofaplugin/AssistSofaObject.h>
#include <assist/xml/ConnectionLoading.h>
#include <sofa/simulation/SceneCheckMainRegistry.h>
#include <assist/xml/SofaParamsWrapper.h>
#include <assist/xml/SofaRoot.h>
#include <assist/visual/internaldata/InternalDataSaveStatus.h>

namespace assist::xml {

template<class SOFA_VEC>
typename SOFA_VEC::value_type find(const std::string & name,const SOFA_VEC & sofa) {
    for (auto it = sofa.cbegin();it!=sofa.cend();it++) {
        if ((*it)->getName() == name)
            return *it;
    }

    return NULL;
}

class SofaXMLSaveStatus : public visual::VisualSaveStatus {
public:

    typedef std::shared_ptr<SofaXMLSaveStatus> SPtr;

    SofaXMLSaveStatus()
    : m_mode(2) {}

    void draw(const char * name) {
        if (m_mode == 0) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,0,0,255)) ;
        else if (m_mode == 1) ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0,255,0,255)) ;
        else ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(255,255,0,255)) ;

        if (ImGui::Button(name)) {
            m_mode++;
            if (m_mode>=3) m_mode = 0;
        }


        ImGui::PopStyleColor() ;
    }

    bool save(core::BaseParams *, std::ostringstream & is) override {
        return false;
    }

private:
    unsigned m_mode;
};

bool load(sofaplugin::BaseAssistSofaObject * object,core::helper::TreeElement::SPtr parent) {
    for (auto it = parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->first == "type") continue;
        if (it->first == "template") continue;
//        if (it->first == "src") continue;

        if (!it->second.empty()) {
            if (it->second[0] == ConnectionLoading::linkStr()[0]) continue;
            if (it->second[0] == '@') continue;
        }

////        desc.setAttribute(it->first,it->second);
        sofa::core::objectmodel::BaseData * data = find(it->first,object->getDataFields());
        if (data==NULL) {
//            std::cerr << "Cannot find data " << it->first << std::endl;
            continue;
        }

        auto sofa = sofaplugin::toAssist(data);
        sofa->internalData().create<core::SaveStatus,SofaXMLSaveStatus>();

//        if (! data->read(it->second)) {
//            std::cerr << "Cannot read data " << it->first << std::endl;
//            continue;
//        }
    }

//    for (auto it = parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
//        if (it->first == "src") continue;
//        if (it->second.empty() || it->second[0] != '@') continue;

//        sofa::core::objectmodel::BaseLink * link = find(it->first,object->getLinks());
//        if (link==NULL) {
//            std::cerr << "Cannot find link " << it->first << std::endl;
//            continue;
//        }

//        if (! link->read(it->second)) {
//            std::cerr << "Cannot read link " << it->first << std::endl;
//            continue;
//        }
//    }


    object->internalData().create<LoadedSofaValue>(parent);
    for (auto it=parent->attributes().cbegin();it!=parent->attributes().cend();it++) {
        if (it->second.empty()) continue;
        if (it->second[0] != ConnectionLoading::linkStr()[0]) continue;

        auto connections=ConnectionLoading::splitLinks(it->second);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                SofaConnectionLoading::SPtr l(new SofaConnectionLoading(object));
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
        auto wrapper = sofaplugin::toAssist(data);
        if (!wrapper) continue;

        xml::XMLFactory::save(wrapper,elm);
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

