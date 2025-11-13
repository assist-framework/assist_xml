#pragma once

#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>
#include <assist/core/model/BaseLinks.h>
#include <assist/xml/core/BaseParams.h>

namespace assist::xml {

static bool save(core::BaseConnectable * c, TreeElement * /*component*/) {
    std::cerr << "CANNOT SAVE BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}

static bool load(core::BaseConnectable * c, TreeElement * /*parent*/) {
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << "(" << core::helper::NameDecoder::decodeClassName(typeid(*c)) << ")" << std::endl;
    return false;
}


static bool connect_input(core::BaseConnectable * c, TreeElement * component) {
    if (component->Value() != "ConnectionLoading") {
//            std::cerr << "Cannot load connection " <<  component->Value() << " you must use the connectionloading system" << std::endl;
        return false;
    }

    if (component->Attribute("owner")) {
        std::string owner(component->Attribute("owner"));
        std::string pin(component->Attribute("pin"));

        auto dst_node = core::Context::getRootContext()->getNode(owner);
        if (dst_node == NULL) {
            std::cerr << "No dest node " << owner << std::endl;
            return false;
        }

#ifdef NOINPUT
        auto c_dest = dst_node->getConnectable(pin);
        if (c_dest==NULL) {
            std::cerr << "No connectable input " << pin << std::endl;
            return false;
        }
        if (c->canAddInput(c_dest)) {
            c->addInput(c_dest);
            return true;
        }

        if (c_dest->canAddOutput(c)) {
            c_dest->addOutput(c);
            return true;
        }
#endif
    } else {
        std::string pin(component->Attribute("pin"));
        auto dst_node = core::Context::getRootContext()->getData(pin).lock();
        if (dst_node == NULL) return false;
#ifdef NOINPUT
        if (c->canAddInput(dst_node.get())) {
            c->addInput(dst_node.get());
            return true;
        }

        if (dst_node->canAddOutput(c)) {
            dst_node->addOutput(c);
            return true;
        }
#endif
    }

    return false;
}

static bool connect_output(core::BaseConnectable * c, TreeElement * component) {
    if (component->Value() != "ConnectionLoading") {
        std::cerr << "Cannot load connection " <<  component->Value() << " you must use the connectionloading system" << std::endl;
        return false;
    }

    if (component->Attribute("owner")) {
        std::string owner(component->Attribute("owner"));
        std::string pin(component->Attribute("pin"));

        auto dst_node = core::Context::getRootContext()->getNode(owner);
        if (dst_node == NULL) {
            std::cerr << "No dest node " << owner << std::endl;
            return false;
        }

#ifdef NOINPUT
        auto c_dest = dst_node->getConnectable(pin);
        if (c_dest==NULL) {
            std::cerr << "No connectable input " << pin << std::endl;
            return false;
        }
        if (c->canAddOutput(c_dest)) {
            c->addOutput(c_dest);
            return true;
        }

        if (c_dest->canAddInput(c)) {
            c_dest->addInput(c);
            return true;
        }
#endif
    } else {
        std::string pin(component->Attribute("pin"));
        auto dst_node = core::Context::getRootContext()->getData(pin).lock();
        if (dst_node == NULL) return false;
#ifdef NOINPUT
        if (c->canAddOutput(dst_node.get())) {
            c->addOutput(dst_node.get());
            return true;
        }

        if (dst_node->canAddInput(c)) {
            dst_node->addInput(c);
            return true;
        }
#endif
    }

    return false;
}

static bool save_input_links(core::BaseConnectable * c,TreeElement * component) {
#ifdef NOINPUT
    auto & inputs = c->getInputs();
    if (inputs.size()) {
        std::string link;
        for (auto it = inputs.cbegin();it!=inputs.cend();it++) {
            if (it != inputs.cbegin()) link+=" ";
            link += ConnectionLoading::getPath(*it);
        }
        component->setAttribute(c->getName(),link);
    }
#endif
    return true;
}

static bool save_output_links(core::BaseConnectable * c,TreeElement * component) {
#ifdef NOINPUT
    auto & outputs = c->getOutputs();

    if (outputs.size()) {
        std::string link;
        for (auto it = outputs.cbegin();it!=outputs.cend();it++) {
            if (it != outputs.cbegin()) link+=" ";
            link += ConnectionLoading::getPath(*it);
        }
        component->setAttribute(c->getName(),link);
    }
#endif
    return true;
}

static bool save(core::BaseDataLinkIn* c, TreeElement * component) {
    return save_input_links(c,component);
}

static bool load(core::BaseDataLinkIn* c, TreeElement * component) {
    return connect_input(c,component);
}

static bool save(core::BaseDataLinkOut* c, TreeElement * component) {
    return save_output_links(c,component);
}

static bool load(core::BaseDataLinkOut* c, TreeElement * component) {
    return connect_output(c,component);
}

static bool save(core::BaseDataLinkInOut* c, TreeElement * component) {
    if (c->getLinked()) return save_input_links(c,component);
    else return save((core::BaseData*)c,component);
}

static bool load(core::BaseDataLinkInOut* c, TreeElement * component) {
    if (connect_input(c,component)) return true;

    return load((core::BaseData*)c,component);
}

static bool save(core::BaseSignalOut* c, TreeElement * component) {
    return save_output_links(c,component);
}

static bool load(core::BaseSignalOut* c, TreeElement * component) {
    return connect_output(c,component);
}

static bool save(core::BaseDataListInput* c, TreeElement * component) {
    return save_input_links(c,component);
}

static bool load(core::BaseDataListInput* c, TreeElement * component) {
    return connect_input(c,component);
}

static bool save(core::BaseDataOut * c, TreeElement * /*component*/) {
//    return load((core::BaseData*)c,component);
    return true;
}

static bool load(core::BaseDataOut * c, TreeElement * component) {
    return load((core::BaseData*)c,component);
}


}

