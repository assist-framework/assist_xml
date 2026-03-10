#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/xml/XML_BaseParams.h>
#include <assist/xml/XML_ConnectionLoading.h>

namespace assist::xml {

namespace XML_BaseDataLinkIn {

    static bool save(core::BaseDataLinkIn* c, TreeElement * component) {
        if (c->getLinked()) {
            std::string link = BaseConnectionLoading::getPath(c->getLinked());
            component->addAttribute(c->getName(),link)->bind(c);
        }
        return true;
    }

    static bool load(core::BaseDataLinkIn* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto connections=BaseConnectionLoading::splitLinks(value);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
            }
            attr->bind(c);
            return true;
        }

        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataLinkIn>(&load);
        XMLSaveFactory::add<core::BaseDataLinkIn>(&save);
    }

}

namespace XML_BaseDataLinkOut {

    static bool save(core::BaseDataLinkOut* c, TreeElement * component) {
        if (c->getLinked()) {
            std::string link = BaseConnectionLoading::getPath(c->getLinked());
            component->addAttribute(c->getName(),link)->bind(c);
        }
        return true;
    }

    static bool load(core::BaseDataLinkOut* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto connections=BaseConnectionLoading::splitLinks(value);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
            }
            attr->bind(c);
            return true;
        }

        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataLinkOut>(&load);
        XMLSaveFactory::add<core::BaseDataLinkOut>(&save);
    }

}

namespace XML_BaseDataLinkInOut {

    static bool save(core::BaseDataLinkInOut* c, TreeElement * component) {
        if (auto link = dynamic_cast<core::BaseConnectable*>(c->getLinked())) {
            std::string str_link = BaseConnectionLoading::getPath(link);
            component->addAttribute(c->getName(),str_link)->bind(c);
            return true;
        }
        return XML_BaseData::save(c,component);
    }

    static bool load(core::BaseDataLinkInOut* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto connections=BaseConnectionLoading::splitLinks(value);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
            }
            attr->bind(c);
            return true;
        } else {
            return XML_BaseData::load(c,component);
        }
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataLinkInOut>(&load);
        XMLSaveFactory::add<core::BaseDataLinkInOut>(&save);
    }

}

namespace XML_BaseSignalOut {

    static bool save(core::BaseSignalOut* /*c*/, TreeElement * /*component*/) {
        return true;
    }

    static bool load(core::BaseSignalOut* /*c*/, TreeElement * /*component*/) {
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseSignalOut>(&load);
        XMLSaveFactory::add<core::BaseSignalOut>(&save);
    }

}

namespace XML_BaseDataListInput {

    static bool save(core::BaseDataListInput* c, TreeElement * component) {
        if (c->getLinked().empty()) return true;

        std::string link;
        for (unsigned i=0;i<c->getLinked().size();i++) {
            if (i != 0) link+=" ";
            link += BaseConnectionLoading::getPath(c->getLinked()[i]);
        }
        component->addAttribute(c->getName(),link)->bind(c);

        return true;
    }

    static bool load(core::BaseDataListInput* c, TreeElement * component) {
        auto attr = component->Attribute(c->getName());
        if (! attr) return true;

        std::string value = attr->get();

        auto connections=BaseConnectionLoading::splitLinks(value);
        if (!connections.empty()) {
            for (unsigned i=0;i<connections.size();i++) {
                component->getRoot()->add_connection(BaseConnectionLoading::SPtr(new LinkConnectionLoading(c,connections[i])));
            }
            attr->bind(c);
            return true;
        }

        return false;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataListInput>(&load);
        XMLSaveFactory::add<core::BaseDataListInput>(&save);
    }
}

namespace XML_BaseDataOut {

    static bool save(core::BaseDataOut * c, TreeElement * component) {
        return XML_BaseData::save(c,component);
    }

    static bool load(core::BaseDataOut * c, TreeElement * component) {
        return XML_BaseData::load(c,component);
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseDataOut>(&load);
        XMLSaveFactory::add<core::BaseDataOut>(&save);
    }

}

namespace XML_InputProxy {

    static bool save(core::BaseNodeContext::InputProxy * /*c*/, TreeElement * /*component*/) {
        // component->addAttribute(c->getName(),)
        // return XML_BaseData::save(c,component);
        return true;
    }

    static bool load(core::BaseNodeContext::InputProxy * /*c*/, TreeElement * /*component*/) {
        // return XML_BaseData::load(c,component);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseNodeContext::InputProxy>(&load);
        XMLSaveFactory::add<core::BaseNodeContext::InputProxy>(&save);
    }

}

namespace XML_OutputProxy {

    static bool save(core::BaseNodeContext::OutputProxy * /*c*/, TreeElement * /*component*/) {
        // component->addAttribute(c->getName(),)
        // return XML_BaseData::save(c,component);
        return true;
    }

    static bool load(core::BaseNodeContext::OutputProxy * /*c*/, TreeElement * /*component*/) {
        // return XML_BaseData::load(c,component);
        return true;
    }

    static void initPlugin(void) __attribute__((constructor));
    static void initPlugin(void) {
        XMLLoadFactory::add<core::BaseNodeContext::OutputProxy>(&load);
        XMLSaveFactory::add<core::BaseNodeContext::OutputProxy>(&save);
    }

}

}

