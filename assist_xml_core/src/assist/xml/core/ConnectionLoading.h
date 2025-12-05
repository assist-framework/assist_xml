#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/core/Context.h>
#include <assist/xml/core/Container.h>

namespace assist::xml {

template<class T>
class LinkConnectionLoading : public BaseConnectionLoading {
public:

    LinkConnectionLoading(T * l,const std::string & x)
    : m_link(l)
    , m_xml(x)
    {}

    bool load() override {
        auto n = m_xml.find('.');
        if (n==m_xml.npos) {
            std::string datanode = m_xml.substr(1);
            core::BaseDataSignal * node = dynamic_cast<core::BaseDataSignal*>(core::Context::getRootContext()->getData(datanode).lock().get());
            if (node) {
                m_link->connect(node);
                if (m_link->isConnected(node)) {
                    return true;
                } else {
                    error << "Cannot connect " << m_link->getName() << " with " << node->getName() << datanode;
                    return false;
                }
            } else {
                error << "no node found with name " << datanode;
                return false;
            }
        } else {
            std::string name_node_dst = m_xml.substr(1,n-1);
            std::string name_pin_dst = m_xml.substr(n+1);
            core::BaseNode * node = core::Context::getRootContext()->getNode(name_node_dst).get();

            if (node) {
                if (auto pin = getData(node,name_pin_dst)) {
                    m_link->connect(pin);
                    if (m_link->isConnected(pin)) {
                        return true;
                    } else {
                        error << "Cannot connect " << m_link->getName() << " with " << node->getName();
                        return false;
                    }
                } else {
                    error << "no pin found with name " << name_pin_dst << " in node " << name_node_dst;
                    return false;
                }
            } else {
                error << "no node found with name " << name_node_dst;
                return false;
            }
        }
        return false;
    }

    static core::BaseDataSignal * getData(core::BaseNode * c,const std::string & name) {
        if (core::BaseLinkContainer * link = dynamic_cast<core::BaseLinkContainer *>(c)) {
//            if (auto res = link->getInputLink(name)) return res;
//            if (auto res = link->getOutputLink(name)) return res;
            if (auto res = link->getInOutputLink(name)) return res;
//            if (auto res = link->getOutputSignal(name)) return res;
//            if (auto res = link->getDataListInput(name)) return res;
            if (auto res = link->getDataOut(name)) return res;
        }

        return NULL;
    }

private:
    T * m_link;
    const std::string m_xml;
};



class SignalConnectionLoading : public BaseConnectionLoading {
public:

    SignalConnectionLoading(core::TaskInput_OnBaseSignal * l,const std::string & x)
    : m_link(l)
    , m_xml(x)
    {}

    bool load() override {
        auto n = m_xml.find('.');
        if (n==m_xml.npos) {
            error << "Cannot find signal no '.' found ";
            return false;
        }

        std::string name_node_dst = m_xml.substr(1,n-1);
        std::string name_pin_dst = m_xml.substr(n+1);
        core::BaseNode * node = core::Context::getRootContext()->getNode(name_node_dst).get();

        if (node) {
            if (auto pin = getSignalOut(node,name_pin_dst)) {
                m_link->connect(pin);
                if (m_link->isConnected(pin)) {
                    return true;
                } else {
                    error << "Cannot connect " << m_link->getName() << " with " << node->getName();
                }
            } if (auto pin = getData(node,name_pin_dst)) {
                m_link->connect(pin);
                if (m_link->isConnected(pin)) {
                    return true;
                } else {
                    error << "Cannot connect " << m_link->getName() << " with " << node->getName();
                }
            } else {
                error << "no pin found with name " << name_pin_dst << " in node " << name_node_dst;
            }
        } else {
            error << "no node found with name " << name_node_dst;
        }

        return false;
    }

    static core::BaseSignalOut * getSignalOut(core::BaseNode * c,const std::string & name) {
        if (core::BaseLocalTask * link = dynamic_cast<core::BaseLocalTask *>(c)) {
//            if (auto res = link->getInputLink(name)) return res;
//            if (auto res = link->getOutputLink(name)) return res;
//            if (auto res = link->getInOutputLink(name)) return res;
            if (auto res = link->getOutputSignal(name)) return res;
//            if (auto res = link->getDataListInput(name)) return res;
//            if (auto res = link->getDataOut(name)) return res;
        }

        return NULL;
    }

    static core::BaseDataSignal * getData(core::BaseNode * c,const std::string & name) {
        if (core::BaseLinkContainer * link = dynamic_cast<core::BaseLinkContainer *>(c)) {
//            if (auto res = link->getInputLink(name)) return res;
//            if (auto res = link->getOutputLink(name)) return res;
            if (auto res = link->getInOutputLink(name)) return res;
//            if (auto res = link->getOutputSignal(name)) return res;
//            if (auto res = link->getDataListInput(name)) return res;
            if (auto res = link->getDataOut(name)) return res;
        }

        return NULL;
    }

private:
    core::TaskInput_OnBaseSignal * m_link;
    const std::string m_xml;
};

//static BaseConnectionLoading::SPtr create_connection_loading(core::BaseNode * node, const std::string & key, const std::string & val) {
//    if (core::BaseLinkContainer * link = dynamic_cast<core::BaseLinkContainer *>(node)) {
//        if (auto res = link->getInputLink(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
//        if (auto res = link->getOutputLink(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
//        if (auto res = link->getInOutputLink(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
////        if (auto res = link->getOutputSignal(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
//        if (auto res = link->getDataListInput(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
////        if (auto res = link->getDataOut(key)) return BaseConnectionLoading::SPtr(new LinkConnectionLoading(res,val));
//    }

//    return NULL;
//}

}

