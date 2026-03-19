#include <assist/xml/TreeElement.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/Context.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml {

void RootTreeElement::load_connections() {
   // //load connection untile at least a new one is loaded
   bool new_connection = true;
   while (new_connection) {
       new_connection = false;
       for (unsigned i=0;i<getConnections().size();i++) {
            if (getConnections()[i]->isLoaded()) continue;
            getConnections()[i]->m_loaded = getConnections()[i]->load_connection();
            new_connection |= getConnections()[i]->isLoaded();
       }
   }

   for (unsigned i=0;i<getConnections().size();i++) {
       if (! getConnections()[i]->isLoaded()) {
           std::cerr << getConnections()[i]->getError() << std::endl;
       }
   }
}

std::string BaseConnectionLoading::getPath(core::BaseConnectable * c) {
    return BaseConnectionLoading::linkStr() + XMLGetConnectablePathFactory::invoke(c);
}

std::vector<std::string> BaseConnectionLoading::splitLinks(const std::string& input) {
    std::vector<std::string> tokens;
    std::string token;
    std::stringstream ss(input);

    while (std::getline(ss, token, ';')) {
        // Trim (optionnel)
        size_t start = token.find_first_not_of(" \t\r\n");
        size_t end = token.find_last_not_of(" \t\r\n");

        if (start != std::string::npos)
            tokens.push_back(token.substr(start, end - start + 1));
        else
            tokens.push_back(""); // token vide ou espaces
    }

    return tokens;
}

// std::vector<std::string> BaseConnectionLoading::splitLinks(const std::string& input) {
//     std::vector<std::string> tokens;

//     if (input.empty()) return tokens;

//     // Ignore les espaces en début de chaîne
//     size_t first_non_space = input.find_first_not_of(" \t\r\n");
//     if (first_non_space == std::string::npos) return tokens; // que des espaces

//     // Vérifie que le premier caractère utile est bien le délimiteur
//     if (input[first_non_space] != linkStr()[0]) return tokens;

//     size_t pos = first_non_space;

//     while (pos < input.size()) {
//         size_t start = input.find(linkStr()[0], pos);
//         if (start == std::string::npos) break;

//         size_t next = input.find(linkStr()[0], start + 1);
//         std::string token = input.substr(start, next - start);

//         // Trim du token (suppression des espaces autour)
//         size_t begin = token.find_first_not_of(" \t\r\n");
//         size_t end = token.find_last_not_of(" \t\r\n");

//         if (begin != std::string::npos && end != std::string::npos)
//             token = token.substr(begin, end - begin + 1);
//         else
//             token.clear(); // Le token ne contient que des espaces

//         tokens.push_back(token);

//         if (next == std::string::npos) break;
//         pos = next;
//     }

//     return tokens;
// }

}

