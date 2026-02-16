#pragma once

#include <assist/core/model/nodes/BaseNode.h>
#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <assist/core/Context.h>
#include <assist/xml/XML_Container.h>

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
                if (auto pin = dynamic_cast<core::BaseDataSignal*>(node->getConnectable(name_pin_dst))) {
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

private:
    T * m_link;
    const std::string m_xml;
};



class SignalConnectionLoading : public BaseConnectionLoading {
public:

    SignalConnectionLoading(core::TaskInput_BaseConnectable * l,const std::string & x)
    : m_link(l)
    , m_xml(x)
    {}

    bool isConnected(core::BaseDataSignal * node) {
        auto & c = m_link->getConnectectedSignals();
        if (c.find(&node->signal_modification) != c.cend()) return true;
        if (c.find(&node->signal_validation) != c.cend()) return true;
        if (c.find(&node->signal_invalidation) != c.cend()) return true;
        return false;
    }

    bool isConnected(core::BaseSignalOut* signal) {
        auto & c = m_link->getConnectectedSignals();
        if (c.find(signal->getSignal()) != c.cend()) return true;
        return false;
    }

    bool load() override {
        auto n = m_xml.find('.');
        if (n==m_xml.npos) {
            std::string datanode = m_xml.substr(1);
            core::BaseDataSignal * node = dynamic_cast<core::BaseDataSignal*>(core::Context::getRootContext()->getData(datanode).lock().get());
            if (node) {
                node->connect(m_link);//->connect(&node->signal_modification);
                if (isConnected(node)) {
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
                auto link_to = node->getConnectable(name_pin_dst);
                if (auto pin = dynamic_cast<core::BaseSignalOut*>(link_to)) {
                    pin->connect(m_link);
                    if (isConnected(pin)) {
                        return true;
                    } else {
                        error << "Cannot connect " << m_link->getName() << " with " << node->getName();
                    }
                } if (auto pin = dynamic_cast<core::BaseDataSignal*>(link_to)) {
                    pin->connect(m_link);
                    if (isConnected(pin)) {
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
        }

        return false;
    }

private:
    core::TaskInput_BaseConnectable * m_link;
    const std::string m_xml;
};

}

