#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>

namespace assist::xml {


class BaseConnectionLoading {
    friend class ConnectionLoading;
public:
    typedef std::shared_ptr<BaseConnectionLoading> SPtr;

    BaseConnectionLoading()
    : m_loaded(false){}

    virtual bool load() = 0;

    virtual std::string toString() = 0;

    bool isLoaded() { return m_loaded; }

protected:
   bool m_loaded;
};

class ConnectionLoading {
public:
    static inline std::string linkStr() { return "~"; }

   static void add(BaseConnectionLoading::SPtr l) {
       getConnections().push_back(l);
   }

   static void load_connections() {
       // //load connection untile at least a new one is loaded
       bool new_connection = true;
       while (new_connection) {
           new_connection = false;
           for (unsigned i=0;i<getConnections().size();i++) {
                if (getConnections()[i]->isLoaded()) continue;
                getConnections()[i]->m_loaded = getConnections()[i]->load();
                new_connection |= getConnections()[i]->isLoaded();
           }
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
    typedef std::shared_ptr<AssistConnectionLoading> SPtr;

    AssistConnectionLoading(core::BaseNode::SPtr node)
    : m_node(node)
    , m_pin(NULL)
    {}

    static void steal_connections(core::helper::TreeElement::SPtr rootElement,core::BaseNode::SPtr node) {
        std::vector<std::string> toDelete;
        for (auto it=rootElement->attributes().cbegin();it!=rootElement->attributes().cend();it++) {
            const std::string & value = it->second;
            if (value[0] == ConnectionLoading::linkStr()[0]) {
                SPtr l(new AssistConnectionLoading(node));
                if (l->parse(it->first,it->second)) {
                    ConnectionLoading::add(l);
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

    bool parse(const std::string & key,const std::string & val) {
        auto n = m_node.lock();
        if (n == NULL) return false;

        m_pin = n->getConnectable(key);

        if (m_pin == NULL) {
            std::cerr << "Node " << n->getName() << " (" << n->getClassName() << ") has no attribute "  << key << std::endl;
            return false;
        }

        m_link = val;

        return true;
    }

    std::string toString() {
        return std::string(" src_pin:") + m_pin->getName() + " dst_pin:" + m_link + " err= " + error;
    }

    bool load() {
         auto n = m_link.find('.');
         if (n==m_link.npos) {
             std::string name_dst = m_link.substr(1);
             auto dst_node = core::Context::getRootContext()->getData(name_dst).lock();
             if (dst_node == NULL) {
                 error = "Data node  " + name_dst + " not found";
                 return false;
             }

             bool loaded = false;
             if (m_pin->canAddInput(dst_node.get())) {
                 m_pin->addInput(dst_node.get());
                 loaded = true;
             }

             if (dst_node.get()->canAddOutput(m_pin)) {
                 dst_node.get()->addOutput(m_pin);
                 loaded = true;
             }
             return loaded;
         } else {
             std::string name_node_dst = m_link.substr(1,n-1);
             std::string name_pin_dst = m_link.substr(n+1);

             auto dst_node = core::Context::getRootContext()->getNode(name_node_dst).lock();
             if (dst_node == NULL) {
                 error = "Node  " + name_node_dst + " not found";
                 return false;
             }

             auto c = dst_node->getConnectable(name_pin_dst);
             if (c==NULL) {
                 error = "No connectable " + name_pin_dst + " in node " + dst_node->getName() + "(" + dst_node->getClassName() + ")";
                 return false;
             }

             bool loaded = false;
             if (m_pin->canAddInput(c)) {
                 m_pin->addInput(c);
                 loaded = true;
             }

             if (c->canAddOutput(m_pin)) {
                 c->addOutput(m_pin);
                 loaded = true;
             }

             return loaded;
         }
    }

private:
   core::BaseNode::WPtr m_node;
   core::BaseConnectable * m_pin;
   std::string m_link;
   std::string error;

};

}

