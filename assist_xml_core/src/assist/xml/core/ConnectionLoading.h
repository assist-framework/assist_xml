#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>


namespace assist::xml {

class ConnectionLoading {
public:

   bool isLoaded() { return m_loaded; }

   bool load() {
        if (m_loaded) return false;

        auto n = m_link.find('.');
        if (n==m_link.npos) {
            std::string name_dst = m_link.substr(1);
            auto dst_node = core::Context::getRootContext()->getData(name_dst).lock();
            if (dst_node == NULL) return false;

            if (m_pin->canAddInput(dst_node.get())) {
                m_pin->addInput(dst_node.get());
                m_loaded = true;
            }

            if (m_pin->canAddOutput(dst_node.get())) {
                m_pin->addOutput(dst_node.get());
                m_loaded = true;
            }
        } else {
            std::string name_node_dst = m_link.substr(1,n);
            std::string name_pin_dst = m_link.substr(n+1);

            auto dst_node = core::Context::getRootContext()->getNode(name_node_dst).lock();
            if (dst_node == NULL) return false;

            auto c = dst_node->getConnectable(name_pin_dst);
            if (c==NULL) return false;

            if (m_pin->canAddInput(c)) {
                m_pin->addInput(c);
                m_loaded = true;
            }

            if (m_pin->canAddOutput(c)) {
                m_pin->addOutput(c);
                m_loaded = true;
            }
        }

       return m_loaded;
   }

   static void steal_connections(core::BaseNode::SPtr node, core::helper::TreeElement::SPtr rootElement,std::vector<ConnectionLoading> & connections) {
       std::vector<std::string> toDelete;
       for (auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
           const std::string & value = it->second;
           if (value[0] == '~') {
               core::BaseConnectable * pin = node->getConnectable(it->first);

               if (pin == NULL) {
                   std::cerr << "Node " << node->getName() << " (" << node->getClassName() << ") has no attribute "  << it->first << std::endl;
               } else {
                   connections.push_back(ConnectionLoading(pin,value));
               }

               toDelete.push_back(it->first);
           }
       }

       for (unsigned i=0;i<toDelete.size();i++) {
           rootElement->delAttribute(toDelete[i]);
       }
   }

   static void load_connections(std::vector<ConnectionLoading> & connections) {
       // //load connection untile at least a new one is loaded
       bool new_connection = true;
       while (new_connection) {
           new_connection = false;
           for (unsigned i=0;i<connections.size();i++)
               new_connection |= connections[i].load();
       }


   //        std::cout << "NB CONNECTIONS : " << connections.size() << std::endl;
       for (unsigned i=0;i<connections.size();i++) {
           if (! connections[i].isLoaded()) {
               std::cerr << "Cannot load connection :" << connections[i] << std::endl;
               //            connections[i]->printError();
           }
       }
   }

   friend inline std::ostream& operator << ( std::ostream& out, const ConnectionLoading & c) {
       return out << " src_pin:" << c.m_pin->getName()
                  << " dst_pin:" << c.m_link;
   }

   ConnectionLoading(core::BaseConnectable * pin, const std::string & link)
    : m_pin(pin)
    , m_link(link)
    , m_loaded(false)
   {}

private:
   core::BaseConnectable * m_pin;
   std::string m_link;
   bool m_loaded;
};



}

