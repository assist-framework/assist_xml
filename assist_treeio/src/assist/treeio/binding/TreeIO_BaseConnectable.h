#pragma once

#include <assist/core/model/Base.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/treeio/binding/TreeIO_BaseParams.h>
#include <assist/treeio/binding/TreeIO_ConnectionLoading.h>

namespace assist::treeio {

static bool addToMultiplex(core::InputProxy * proxy,const std::string & name) {
    if (auto c = dynamic_cast<core::TaskInput_BaseConnectable*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findSignalInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createSignalInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    } else if (auto c = dynamic_cast<core::BaseDataLinkIn*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    } else if (auto c = dynamic_cast<core::BaseDataSignal*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    } else if (auto c = dynamic_cast<core::BaseDataListInput*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    }
    return false;
}

static bool addToMultiplex(core::OutputProxy * proxy,const std::string & name) {
    if (auto c = dynamic_cast<core::BaseSignalOut*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findSignalOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createSignalOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else return false;
    } else if (auto c = dynamic_cast<core::BaseDataLinkOut*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else return false;
    } else if (auto c = dynamic_cast<core::BaseDataListOutput*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    }
    return false;
}

std::vector<std::string> read_links(core::BaseConnectable * c,core::ContainerContext * ctx, RootTreeElement * root, const std::vector<std::string> & tokens) {
    std::vector<std::string> res;

    for (auto str : tokens) {
        if (str.starts_with(BaseConnectionLoading::linkStr())) {
            root->add_connection(BaseConnectionLoading::SPtr(new ConnectionLoading(c,ctx,str)));
        } else {
            res.push_back(str);
        }
    }

    return res;
}

template<class T>
std::vector<std::string> export_connectable(T * c, core::BaseNodeContext* ctx, const std::vector<std::string> & tokens) {
    const std::string inProx = "#in:";
    const std::string outProx = "#out:";
    const std::string inMPlex = "}in:";
    const std::string outMPlex = "}out:";

    std::vector<std::string> res;
    for (auto str : tokens) {
        if (str.starts_with(inProx)) {
            auto name = str.substr(inProx.size());
            if (! c->exportInputToContext(ctx,name)) res.push_back(str);
        } else if (str.starts_with(outProx)) {
            auto name = str.substr(outProx.size());
            if (! c->exportOutputToContext(ctx,name)) res.push_back(str);
        } else if (str.starts_with(inMPlex)) {
            auto name = str.substr(inMPlex.size());

            if (auto prox = c->exportInput()) {
                if (! addToMultiplex(prox,name)) res.push_back(str);;
            } else res.push_back(str);
        } else if (str.starts_with(outMPlex)) {
            auto name = str.substr(outMPlex.size());

            if (auto prox = c->exportOutput()) {
                if (! addToMultiplex(prox,name)) res.push_back(str);;
            } else res.push_back(str);
        } else {
            res.push_back(str);
        }
    }

    return res;
}

template<class T>
static bool connect_link(T * link, core::BaseConnectable * c, std::stringstream  & error) {
    if (auto * data = dynamic_cast<core::DataForceCast*>(c)) {
        data->setForceCast(link->getDataTypeInfo());
        link->connect(data);
        data->clearForceCast();
        if (link->isConnected(data)) return true;
    } else if (auto * data = dynamic_cast<core::BaseDataSignal*>(c)) {
        link->connect(data);
        if (link->isConnected(data)) return true;
    }

    error << link->getName()  << " " << core::helper::NameDecoder::decodeFullName(typeid(T)) << " can only be connected to BaseDataSignal. Provided link to : " << core::helper::NameDecoder::decodeClassName(typeid(*c)) << " " << c->getName();

    return false;
}

namespace TreeIO_BaseDataLinkIn {

    static bool save(core::BaseDataLinkIn* c, TreeElement * component) {
        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsInput(c)) {
                link += std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();
                }
            }
        }

        if (c->getLinked()) {
            //Connection in context
            BaseConnectionLoading::appendPathToOutput(link,c->getConnectableOwner()->getContainerContext(),c->getLinked());
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataLinkIn* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " " << t << std::endl;
        }

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataLinkIn>(&load);
        TreeIOSaveFactory::add<core::BaseDataLinkIn>(&save);
        TreeIOConnectFactory::add<core::BaseDataLinkIn>(&connect_link<core::BaseDataLinkIn>);
    }

}

namespace TreeIO_BaseDataLinkOut {

    static bool save(core::BaseDataLinkOut* c, TreeElement * component) {
        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsOutput(c)) {
                link += std::string("#out:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}out:") + m->getName();
                }
            }
        }

        if (c->getLinked()) {
            //Connection in context
            BaseConnectionLoading::appendPathToInput(link,c->getConnectableOwner()->getContainerContext(),c->getLinked());
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataLinkOut* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " " << t << std::endl;
        }

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataLinkOut>(&load);
        TreeIOSaveFactory::add<core::BaseDataLinkOut>(&save);
        TreeIOConnectFactory::add<core::BaseDataLinkOut>(&connect_link<core::BaseDataLinkOut>);
    }

}

namespace TreeIO_BaseDataLinkInOut {

    std::string save_value(core::BaseData * c) {
        std::string value = c->getValueString();
        if (value == c->getDefaultValueString()) return "";

        if (SaveStatus * s = c->internalData().get<SaveStatus>()) {
            std::ostringstream is;
            if (s->save(c,is)) return is.str();
            else return "";
        }

        if (c->getNbModification() == 0) return "";
        return value;
    }

    static bool save(core::BaseDataLinkInOut* c, TreeElement * component) {
        std::string link = c->getLinked() ? "" : save_value(c);

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsInput(c)) {
                link += std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();
                }
            }
            if (auto p = node->findExportedAsOutput(c)) {
                if (!link.empty()) link+= ";";
                link += std::string("#out:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}out:") + m->getName();
                }
            }
        }

        if (c->getLinked()) {
            //Connection in context
            BaseConnectionLoading::appendPathToOutput(link,c->getConnectableOwner()->getContainerContext(),c->getLinked());
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataLinkInOut* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        // auto connections=BaseConnectionLoading::splitLinks(value);
        // if (!connections.empty()) {
        //     for (unsigned i=0;i<connections.size();i++) {
        //         component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
        //     }
        //     attr->bind(c);
        //     return true;
        // } else {
        //     return
        // }

        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        for (auto t : tokens) c->setValueString(t.c_str());

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataLinkInOut>(&load);
        TreeIOSaveFactory::add<core::BaseDataLinkInOut>(&save);
        TreeIOConnectFactory::add<core::BaseDataLinkInOut>(&connect_link<core::BaseDataLinkInOut>);
    }

}

namespace TreeIO_BaseSignalOut {

    static bool save(core::BaseSignalOut* c, TreeElement * component) {
        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsOutput(c)) {
                link += std::string("#out:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}out:") + m->getName();
                }
            }
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseSignalOut* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " " << t << std::endl;
        }

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseSignalOut>(&load);
        TreeIOSaveFactory::add<core::BaseSignalOut>(&save);
    }

}

namespace TreeIO_BaseDataListInput {

    static bool save(core::BaseDataListInput* c, TreeElement * component) {
        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsInput(c)) {
                link += std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();
                }
            }
        }

        //connections in context
        for (unsigned i=0;i<c->getLinked().size();i++) {
            BaseConnectionLoading::appendPathToOutput(link,c->getConnectableOwner()->getContainerContext(),c->getLinked()[i]);
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataListInput* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        // auto connections=BaseConnectionLoading::splitLinks(value);
        // if (!connections.empty()) {
        //     for (unsigned i=0;i<connections.size();i++) {
        //         component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
        //     }
        //     attr->bind(c);
        //     return true;
        // }

        // return false;
        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " - " << t << std::endl;
        }

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataListInput>(&load);
        TreeIOSaveFactory::add<core::BaseDataListInput>(&save);
        TreeIOConnectFactory::add<core::BaseDataListInput>(&connect_link<core::BaseDataListInput>);
    }
}

namespace TreeIO_BaseDataListOutput {

    static bool save(core::BaseDataListOutput* c, TreeElement * component) {
        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsOutput(c)) {
                link += std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();
                }
            }
        }

        //connections in context
        for (unsigned i=0;i<c->getLinked().size();i++) {
            BaseConnectionLoading::appendPathToOutput(link,c->getConnectableOwner()->getContainerContext(),c->getLinked()[i]);
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataListOutput* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        // auto connections=BaseConnectionLoading::splitLinks(value);
        // if (!connections.empty()) {
        //     for (unsigned i=0;i<connections.size();i++) {
        //         component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
        //     }
        //     attr->bind(c);
        //     return true;
        // }

        // return false;
        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " - " << t << std::endl;
        }

        attr->bind(c);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataListOutput>(&load);
        TreeIOSaveFactory::add<core::BaseDataListOutput>(&save);
        TreeIOConnectFactory::add<core::BaseDataListOutput>(&connect_link<core::BaseDataListOutput>);
    }
}

namespace TreeIO_BaseDataOut {

    static bool save(core::BaseDataOut * c, TreeElement * component) {
        std::string link;

        //Export in context
        if (auto node = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext())) {
            if (auto p = node->findExportedAsOutput(c)) {
                link += std::string("#out:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}out:") + m->getName();
                }
            }
        }

        if (SaveStatus * s = c->internalData().get<SaveStatus>()) {
            if (s->getMode() == SaveStatus::MODE_FORCE_SAVE) {
                link += c->getValueString();
            }
        }

        if (! link.empty())
            component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataOut * c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto tokens = read_links(c,c->getConnectableOwner()->getContainerContext(),component->getRoot(),BaseConnectionLoading::splitLinks(value));
        if (auto ctx = dynamic_cast<core::BaseNodeContext*>(c->getConnectableOwner()->getContainerContext()))
            tokens = export_connectable(c,ctx,tokens);

        if (! tokens.empty()) {
            std::cerr << "[TreeIOLoading] " << c->getName() << " cannot read attribute " << attr->Value() << " tokens : " << std::endl;
            for (auto t : tokens) std::cerr << " " << t << std::endl;
        }

        return TreeIO_BaseData::load(c,component);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        TreeIOLoadFactory::add<core::BaseDataOut>(&load);
        TreeIOSaveFactory::add<core::BaseDataOut>(&save);
    }

}

namespace TreeIO_InputProxy {

   // static bool save(core::InputProxy * c, TreeElement * component) {
   //     std::string link;

   //     BaseConnectionLoading::appendPathToOutput(c->getConnectable(),c->getNodeContext(),c->getConnectable()->getLinked());

   //     // component->addAttribute(c->getName(),)
   //     // return TreeIO_BaseData::save(c,component);
   //     return true;
   // }

   // static bool load(core::InputProxy * /*c*/, TreeElement * /*component*/) {
   //     // return TreeIO_BaseData::load(c,component);
   //     return true;
   // }

   //  static void initPlugin(void) __attribute__((constructor));
   //  static void initPlugin(void) {
   //     TreeIOLoadFactory::add<core::InputProxy>(&load);
   //     TreeIOSaveFactory::add<core::InputProxy>(&save);
   //  }

}

namespace TreeIO_OutputProxy {

//    static bool save(core::OutputProxy * /*c*/, TreeElement * /*component*/) {
//        // component->addAttribute(c->getName(),)
//        // return TreeIO_BaseData::save(c,component);
//        return true;
//    }

//    static bool load(core::OutputProxy * /*c*/, TreeElement * /*component*/) {
//        // return TreeIO_BaseData::load(c,component);
//        return true;
//    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
//        TreeIOLoadFactory::add<core::OutputProxy>(&load);
//        TreeIOSaveFactory::add<core::OutputProxy>(&save);
    }

}

}

