#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>

namespace assist::xml {

class BaseConnectionLoading {
public:
    typedef std::shared_ptr<BaseConnectionLoading> SPtr;

    BaseConnectionLoading()
    : m_loaded(false){}

    virtual bool load() = 0;

    virtual std::string toString() = 0;

    virtual bool parse(const std::string & attr, const std::string & val) = 0;

    bool isLoaded() { return m_loaded; }

protected:
   bool m_loaded;
};

class ConnectionLoading {
public:

   template<class LOADING,class... ARGS>
   static void steal_connections(core::helper::TreeElement::SPtr rootElement, ARGS... args) {
       std::vector<std::string> toDelete;
       for (auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
           const std::string & value = it->second;
           if (value[0] == core::BaseConnectable::linkStr()[0]) {
               BaseConnectionLoading::SPtr l(new LOADING(args...));
               if (l->parse(it->first,it->second)) {
                   getConnections().push_back(l);
                   toDelete.push_back(it->first);
               } else {
                   std::cerr << "Cannot parse connection " << rootElement->Value() << " : " << it->first << "=\"" << it->second << "\"" << std::endl;
               }
           }
       }

       for (unsigned i=0;i<toDelete.size();i++) {
           rootElement->delAttribute(toDelete[i]);
       }
   }

   static void load_connections() {
       // //load connection untile at least a new one is loaded
       bool new_connection = true;
       while (new_connection) {
           new_connection = false;
           for (unsigned i=0;i<getConnections().size();i++)
               new_connection |= getConnections()[i]->load();
       }


   //        std::cout << "NB CONNECTIONS : " << connections.size() << std::endl;
       for (unsigned i=0;i<getConnections().size();i++) {
           if (! getConnections()[i]->isLoaded()) {
               std::cerr << "Cannot load connection :" << getConnections()[i]->toString() << std::endl;
           }
       }

       getConnections().clear();
   }

   static std::vector<BaseConnectionLoading::SPtr> & getConnections();

};

class AssistConnectionLoading : public BaseConnectionLoading {
public:
    AssistConnectionLoading(core::BaseNode::SPtr node)
    : m_node(node)
    , m_pin(NULL)
    {}

    bool parse(const std::string & key,const std::string & val) {
        m_pin = m_node->getConnectable(key);

        if (m_pin == NULL) {
            std::cerr << "Node " << m_node->getName() << " (" << m_node->getClassName() << ") has no attribute "  << key << std::endl;
            return false;
        }

        m_link = val;
        return true;
    }

    std::string toString() {
        return std::string(" src_pin:") + m_pin->getName() + " dst_pin:" + m_link;
    }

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
             std::string name_node_dst = m_link.substr(1,n-1);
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

private:
   core::BaseNode::SPtr m_node;
   core::BaseConnectable * m_pin;
   std::string m_link;

};

}

