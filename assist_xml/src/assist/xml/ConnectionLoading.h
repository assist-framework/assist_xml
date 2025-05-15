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

    static bool connect_input(core::BaseConnectable * c, core::helper::TreeElement::SPtr component) {
        if (component->Value() != "ConnectionLoading") {
            std::cerr << "Cannot load connection " <<  component->Value() << " you must use the connectionloading system" << std::endl;
            return false;
        }

        std::string pin(component->Attribute("pin"));

        if (component->Attribute("owner")) {
            std::string owner(component->Attribute("owner"));

            auto dst_node = core::Context::getRootContext()->getNode(owner).lock();
            if (dst_node == NULL) return false;

            auto c_dest = dst_node->getConnectable(pin);
            if (c_dest==NULL) return false;

            if (! c->canAddInput(c_dest)) return false;

            c->addInput(c_dest);
            return true;
        } else {
            auto dst_node = core::Context::getRootContext()->getData(pin).lock();
            if (dst_node == NULL) return false;

            if (! c->canAddInput(dst_node.get())) return false;

            c->addInput(dst_node.get());
            return true;
        }

        return false;
    }

    static bool connect_output(core::BaseConnectable * c, core::helper::TreeElement::SPtr component) {
        if (component->Value() != "ConnectionLoading") {
            std::cerr << "Cannot load connection " <<  component->Value() << " you must use the connectionloading system" << std::endl;
            return false;
        }

        std::string pin(component->Attribute("pin"));

        if (component->Attribute("owner")) {
            std::string owner(component->Attribute("owner"));

            auto dst_node = core::Context::getRootContext()->getNode(owner).lock();
            if (dst_node == NULL) return false;

            auto c_dest = dst_node->getConnectable(pin);
            if (c_dest==NULL) return false;

            if (! c->canAddOutput(c_dest)) return false;

            c->addOutput(c_dest);
            return true;
        } else {
            auto dst_node = core::Context::getRootContext()->getData(pin).lock();
            if (dst_node == NULL) return false;

            if (! c->canAddOutput(dst_node.get())) return false;

            c->addOutput(dst_node.get());
            return true;
        }

        return false;
    }

    static std::string getPath(core::BaseConnectable * c) {
        if (auto node = dynamic_cast<core::BaseDataNode*>(c)) {
            return ConnectionLoading::linkStr() + node->getName();
        } else {
            return ConnectionLoading::linkStr() + c->getOwnerName() + "." + c->getName();
        }
    }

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



}

