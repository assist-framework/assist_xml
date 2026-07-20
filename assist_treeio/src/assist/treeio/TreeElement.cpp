#include <assist/treeio/TreeElement.h>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/Context.h>
#include <assist/treeio/TreeIOFactory.h>

namespace assist::treeio {

void RootTreeElement::load_connections() {
   // //load connection untile at least a new one is loaded
   bool new_connection = true;
   while (new_connection) {
       new_connection = false;
       for(auto connection : getConnections()) {
            if (connection->isLoaded()) continue;
            connection->m_loaded = connection->load_connection();
            new_connection |= connection->isLoaded();
       }
   }

   for (auto connection : getConnections()) {
       if (! connection->isLoaded()) {
           std::cerr << connection->getError() << std::endl;
       }
   }
}

void BaseConnectionLoading::appendPathToInput(std::string & link,core::ContainerContext * ctx, core::BaseConnectable * c) {
    if (ctx == c->getConnectableOwner()->getContainerContext()) { // spectific case the node is directly in the same context as the group
        if (! link.empty()) link += ";";
        link += BaseConnectionLoading::linkStr() + TreeIOGetConnectablePathFactory::invoke(c);
    } else {
        auto lca = core::BaseNodeContext::findLCA(ctx,c->getConnectableOwner()->getContainerContext());
        auto dest_ctx = c->getConnectableOwner()->getContainerContext();
        while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

        if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
            auto p_in = node_ctx->findExportedAsInput(c);
            if (p_in) {
                if (! link.empty()) link += ";";
                link += BaseConnectionLoading::linkStr() + node_ctx->getName() + "." + p_in->getName();
            }
        }
    }
}

void BaseConnectionLoading::appendPathToOutput(std::string & link,core::ContainerContext * ctx, core::BaseConnectable * c) {
    if (ctx == c->getConnectableOwner()->getContainerContext()) { // spectific case the node is directly in the same context as the group
        if (! link.empty()) link += ";";
        link += BaseConnectionLoading::linkStr() + TreeIOGetConnectablePathFactory::invoke(c);
    } else {
        auto lca = core::BaseNodeContext::findLCA(ctx,c->getConnectableOwner()->getContainerContext());
        auto dest_ctx = c->getConnectableOwner()->getContainerContext();
        while (dest_ctx && dest_ctx->getParent() !=  lca) dest_ctx = dest_ctx->getParent();

        if (auto node_ctx = dynamic_cast<core::BaseNodeContext*>(dest_ctx)) {
            auto p_out = node_ctx->findExportedAsOutput(c);
            if (p_out) {
                if (! link.empty()) link += ";";
                link += BaseConnectionLoading::linkStr() + node_ctx->getName() + "." + p_out->getName();
            }
        }
    }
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

