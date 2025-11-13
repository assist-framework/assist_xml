#include <assist/xml/TreeElement.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/Context.h>

namespace assist::xml {

void RootTreeElement::load_connections() {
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

std::string BaseConnectionLoading::getPath(core::BaseConnectable * c) {
    if (auto node = dynamic_cast<core::BaseDataNode*>(c)) {
        return BaseConnectionLoading::linkStr() + node->getName();
    } else {
        return BaseConnectionLoading::linkStr() + c->getOwnerPath() + "." + c->getName();
    }
}

ConnectionLoadingElement::SPtr BaseConnectionLoading::createFromLink(const std::string & val) {
    auto n = val.find('.');
    if (n==val.npos) {
        auto res = ConnectionLoadingElement::SPtr(new ConnectionLoadingElement());
        res->setAttribute("pin",val.substr(1));
        return res;
    } else {
        auto res = ConnectionLoadingElement::SPtr(new ConnectionLoadingElement());
        std::string name_node_dst = val.substr(1,n-1);
        std::string name_pin_dst = val.substr(n+1);

        res->setAttribute("owner",name_node_dst);
        res->setAttribute("pin",name_pin_dst);
        return res;
    }
}

std::vector<std::string> BaseConnectionLoading::splitLinks(const std::string& input) {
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

}

