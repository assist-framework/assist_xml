#pragma once

#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
// #include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>
#include <iostream>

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
    typedef std::shared_ptr<ConnectionLoading> SPtr;

    static inline std::string linkStr() { return "~"; }

    virtual ~ConnectionLoading();

    static bool connect_input(core::BaseConnectable * c, TreeElement::SPtr component) {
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

            auto c_dest = dst_node->getConnectable(pin);
            if (c_dest==NULL) {
                std::cerr << "No connectable input " << pin << std::endl;
                return false;
            }
#ifdef NOINPUT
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

    static bool connect_output(core::BaseConnectable * c, TreeElement::SPtr component) {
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

            auto c_dest = dst_node->getConnectable(pin);
            if (c_dest==NULL) {
                std::cerr << "No connectable input " << pin << std::endl;
                return false;
            }
#ifdef NOINPUT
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

    static TreeElement::SPtr createFromLink(const std::string & val) {

        auto n = val.find('.');
        if (n==val.npos) {
            auto res = TreeElement::create("ConnectionLoading");
            res->setAttribute("pin",val.substr(1));
            return res;
        } else {
            auto res = TreeElement::create("ConnectionLoading");
            std::string name_node_dst = val.substr(1,n-1);
            std::string name_pin_dst = val.substr(n+1);

            res->setAttribute("owner",name_node_dst);
            res->setAttribute("pin",name_pin_dst);
            return res;
        }
    }

    static std::string getPath(core::BaseConnectable * c) {
        if (auto node = dynamic_cast<core::BaseDataNode*>(c)) {
            return ConnectionLoading::linkStr() + node->getName();
        } else {
            return ConnectionLoading::linkStr() + c->getOwnerPath() + "." + c->getName();
        }
    }

    static bool save_input_links(core::BaseConnectable * c,TreeElement::SPtr component) {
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

    static bool save_output_links(core::BaseConnectable * c,TreeElement::SPtr component) {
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

       for (unsigned i=0;i<getConnections().size();i++) {
           if (! getConnections()[i]->isLoaded()) {
               std::cerr << "Cannot load connection " << core::helper::NameDecoder::decodeClassName(typeid(*getConnections()[i].get())) << " : " << getConnections()[i]->toString() << std::endl;
           }
       }
    }

    // static std::vector<BaseConnectionLoading::SPtr> & getConnections();

    static std::vector<std::string> splitLinks(const std::string& input) {
        std::vector<std::string> tokens;

        if (input.empty()) return tokens;

        // Ignore les espaces en début de chaîne
        size_t first_non_space = input.find_first_not_of(" \t\r\n");
        if (first_non_space == std::string::npos) return tokens; // que des espaces

        // Vérifie que le premier caractère utile est bien le délimiteur
        if (input[first_non_space] != linkStr()[0]) return tokens;

        size_t pos = first_non_space;

        while (pos < input.size()) {
            size_t start = input.find(linkStr()[0], pos);
            if (start == std::string::npos) break;

            size_t next = input.find(linkStr()[0], start + 1);
            std::string token = input.substr(start, next - start);

            // Trim du token (suppression des espaces autour)
            size_t begin = token.find_first_not_of(" \t\r\n");
            size_t end = token.find_last_not_of(" \t\r\n");

            if (begin != std::string::npos && end != std::string::npos)
                token = token.substr(begin, end - begin + 1);
            else
                token.clear(); // Le token ne contient que des espaces

            tokens.push_back(token);

            if (next == std::string::npos) break;
            pos = next;
        }

        return tokens;
    }

    static SPtr allocate();

    static std::vector<BaseConnectionLoading::SPtr> & getConnections();

private:
    std::vector<BaseConnectionLoading::SPtr> m_connections;


};



}

