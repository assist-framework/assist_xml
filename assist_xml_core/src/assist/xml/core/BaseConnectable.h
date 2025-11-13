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


//bool BaseConnectionLoading::save_input_links(core::BaseConnectable * c,TreeElement * component) {
//#ifdef NOINPUT
//    auto & inputs = c->getInputs();
//    if (inputs.size()) {
//        std::string link;
//        for (auto it = inputs.cbegin();it!=inputs.cend();it++) {
//            if (it != inputs.cbegin()) link+=" ";
//            link += ConnectionLoading::getPath(*it);
//        }
//        component->setAttribute(c->getName(),link);
//    }
//#endif
//    return true;
//}

//bool BaseConnectionLoading::save_output_links(core::BaseConnectable * c,TreeElement * component) {
//#ifdef NOINPUT
//    auto & outputs = c->getOutputs();

//    if (outputs.size()) {
//        std::string link;
//        for (auto it = outputs.cbegin();it!=outputs.cend();it++) {
//            if (it != outputs.cbegin()) link+=" ";
//            link += ConnectionLoading::getPath(*it);
//        }
//        component->setAttribute(c->getName(),link);
//    }
//#endif
//    return true;
//}

static bool save(core::BaseDataLinkIn* c, TreeElement * component) {
    if (c->getLinked()) {
        std::string link = BaseConnectionLoading::getPath(c->getLinked());
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseDataLinkIn* /*c*/, TreeElement * /*component*/) {
    return true;//BaseConnectionLoading::connect_input(c,component);
}

static bool save(core::BaseDataLinkOut* c, TreeElement * component) {
    if (c->getLinked()) {
        std::string link = BaseConnectionLoading::getPath(c->getLinked());
        component->setAttribute(c->getName(),link);
    }
    return true;
}

static bool load(core::BaseDataLinkOut* /*c*/, TreeElement * /*component*/) {
    return true;//BaseConnectionLoading::connect_output(c,component);
}

static bool save(core::BaseDataLinkInOut* c, TreeElement * component) {
    if (auto link = dynamic_cast<core::BaseConnectable*>(c->getLinked())) {
        std::string str_link = BaseConnectionLoading::getPath(link);
        component->setAttribute(c->getName(),str_link);
        return true;
    }
    return save((core::BaseData*)c,component);
}

static bool load(core::BaseDataLinkInOut* /*c*/, TreeElement * /*component*/) {
//    if (BaseConnectionLoading::connect_input(c,component)) return true;

    return true;
}

static bool save(core::BaseSignalOut* c, TreeElement * component) {
//    return BaseConnectionLoading::save_output_links(c,component);
    return true;
}

static bool load(core::BaseSignalOut* /*c*/, TreeElement * /*component*/) {
    return true;//BaseConnectionLoading::connect_output(c,component);
}

static bool save(core::BaseDataListInput* c, TreeElement * component) {
    if (c->getLinked().empty()) return true;

    std::string link;
    for (unsigned i=0;i<c->getLinked().size();i++) {
        if (i != 0) link+=" ";
        link += BaseConnectionLoading::getPath(c->getLinked()[i]);
    }

    return true;
}

static bool load(core::BaseDataListInput* /*c*/, TreeElement * /*component*/) {
    return true;//BaseConnectionLoading::connect_input(c,component);
}

static bool save(core::BaseDataOut * c, TreeElement * /*component*/) {
//    return load((core::BaseData*)c,component);
    return true;
}

static bool load(core::BaseDataOut * c, TreeElement * component) {
    return load((core::BaseData*)c,component);
}


}

