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















std::vector<std::string> read_links(core::BaseConnectable * c,core::ContainerContext * ctx, RootTreeElement * root, const std::vector<std::string> & tokens) {
    std::vector<std::string> res;

    for (auto str : tokens) {
        if (str.starts_with(BaseConnectionLoading::linkStr())) {
            root->add_connection(BaseConnectionLoading::SPtr(new ConnectionLoading(c,ctx,str)));
        } else {
            res.push_back(str);
        }
    }

    return res;
}







                link += std::string("#in:") + p->getName();

                if (auto m = p->getMultiplex()) {
                    if (!link.empty()) link+= ";";
                    link += std::string("}in:") + m->getName();

                    attr->addMultiplex(m->getName());
                }

                
                
                
                
                
                
                
                
                
                
                
                
                
                
                
                

static bool addToMultiplex(core::InputProxy * proxy,const std::string & name) {
    if (auto c = dynamic_cast<core::TaskInput_BaseConnectable*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findSignalInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createSignalInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    } else if (auto c = dynamic_cast<core::BaseDataLinkIn*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    } else if (auto c = dynamic_cast<core::BaseDataSignal*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    } else if (auto c = dynamic_cast<core::BaseDataListInput*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = prgitoxy->getNodeContext()->createLinkInputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    }
    return false;
}

static bool addToMultiplex(core::OutputProxy * proxy,const std::string & name) {
    if (auto c = dynamic_cast<core::BaseSignalOut*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findSignalOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createSignalOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else return false;
    } else if (auto c = dynamic_cast<core::BaseDataLinkOut*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else return false;
    } else if (auto c = dynamic_cast<core::BaseDataListOutput*>(proxy->getConnectable())) {
        if (auto * mplex = proxy->getNodeContext()->findLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        } else if (auto * mplex = proxy->getNodeContext()->createLinkOutputMultiplex(name)) {
            return mplex->addMultiplex(c);
        }
    }
    return false;
}


template<class T>
std::vector<std::string> export_connectable(T * c, core::BaseNodeContext* ctx, const std::vector<std::string> & tokens) {
    const std::string inProx = "#in:";
    const std::string outProx = "#out:";
    const std::string inMPlex = "}in:";
    const std::string outMPlex = "}out:";

    std::vector<std::string> res;
    for (auto str : tokens) {
        if (str.starts_with(inProx)) {
            auto name = str.substr(inProx.size());
            if (! c->exportInputToContext(ctx,name)) res.push_back(str);
        } else if (str.starts_with(outProx)) {
            auto name = str.substr(outProx.size());
            if (! c->exportOutputToContext(ctx,name)) res.push_back(str);
        } else if (str.starts_with(inMPlex)) {
            auto name = str.substr(inMPlex.size());

            if (auto prox = c->exportInput()) {
                if (! addToMultiplex(prox,name)) res.push_back(str);;
            } else res.push_back(str);
        } else if (str.starts_with(outMPlex)) {
            auto name = str.substr(outMPlex.size());

            if (auto prox = c->exportOutput()) {
                if (! addToMultiplex(prox,name)) res.push_back(str);;
            } else res.push_back(str);
        } else {
            res.push_back(str);
        }
    }

    return res;
}                
