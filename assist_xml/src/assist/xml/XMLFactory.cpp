#include <assist/xml/XMLFactory.h>
#include <assist/core/model/Context.h>

namespace assist::xml {

std::string compute_path_from_context(core::Context * ) {
    return "";
}

std::string compute_path_from_node(core::BaseNode * node) {
    return node->getName();
}

std::string compute_path_from_datanode(core::BaseDataNode * node) {
    return node->getName();
}

std::string compute_path_from_connectable(core::BaseConnectable * c) {
    return (c->getConnectableOwner()) ?
        XMLGetConnectablePathFactory::invoke(c->getConnectableOwner()) + "." + c->getName() : c->getName();
}

std::string compute_path_from_proxy_input(core::InputProxy * c) {
    return (c->getNodeContext()) ?
        std::string(c->getNodeContext()->getName()) + "." + c->getName() : c->getName();
}

std::string compute_path_from_proxy_output(core::OutputProxy * c) {
    return (c->getNodeContext()) ?
        std::string(c->getNodeContext()->getName()) + "." + c->getName() : c->getName();
}

// static core::BaseConnectable * getConnectableInDataNode(core::BaseDataNode * node,const std::string & name) {
//     if (name.empty()) return node;

//     for (auto p : node->getParams()) {
//         if (p->getName() == name) {
//             if (auto c = p->toConnectable())
//                 return c;
//         }
//     }

//     return NULL;
// }

static core::BaseConnectable * getConnectableInBaseNode(core::BaseNode * node,const std::string & name) {
    for (auto c : node->getConnectable())
        if (c->getName() == name) return c;

    return NULL;
}


// static core::BaseConnectable * getConnectableInTaskNode(core::TaskNode * tasknode,const std::string & name) {
//     for (auto p : tasknode->getParams()) {
//         if (p->getName() == name) {
//             if (auto c = p->toConnectable())
//                 return c;
//         }
//     }

//     for (auto c : tasknode->getLinks()) if (c->getName() == name) return c;
//     for (auto d : tasknode->getDataIn()) if (d->getName() == name) return d;
//     for (auto d : tasknode->getDataOut()) if (d->getName() == name) return d;

//     for (unsigned i=0;i<tasknode->getTasks().size();i++) {
//         auto task = tasknode->getTasks()[i];
//         for (auto p : task->get_inputs()) {
//             if (auto c = dynamic_cast<core::BaseConnectable*>(p)) {
//                 if (c->getName() == name) return c;
//             }
//         }

//         for (auto it=task->getOutputSignals().begin();it!=task->getOutputSignals().end();++it) if ((*it)->getName() == name) return *it;
//     }

//     return NULL;
// }

static inline void splitFirst(const std::string& path,std::string& head,std::string& tail)
{
    size_t dot = path.find('.');
    size_t slash = path.find('/');

    size_t pos;

    if (dot == std::string::npos) pos = slash;
    else if (slash == std::string::npos) pos = dot;
    else pos = std::min(dot, slash);

    if (pos == std::string::npos) {
        head = path;
        tail.clear();
    } else {
        head = path.substr(0, pos);
        tail = path.substr(pos + 1);
    }
}

static core::BaseConnectable * getConnectableInBaseNodeContext(core::BaseNodeContext * context, const std::string & path) {
    if (!context || path.empty())
        return nullptr;

    for (auto c : context->getConnectable())
        if (c->getName() == path) return c;

    std::string head, tail;
    splitFirst(path, head, tail);

    for (auto input : context->inputProxies())
        if (input->getName() == head)
            return input->getConnectable();

    for (auto output : context->outputProxies())
        if (output->getName() == head)
            return output->getConnectable();

    if (auto child = context->getNode(head)) {
        if (tail.empty())
            return dynamic_cast<core::BaseConnectable*>(child);
        return XMLGetConnectableFactory::invoke(child, tail);
    }

    return nullptr;
}

static core::BaseConnectable * getConnectableInContext(core::Context * context, const std::string & path) {
    if (!context || path.empty()) return nullptr;

    std::string head, tail;
    splitFirst(path, head, tail);

    if (auto child = context->getNode(head)) {
        if (tail.empty())
            return dynamic_cast<core::BaseConnectable*>(child);

        return XMLGetConnectableFactory::invoke(child, tail);
    }

    return nullptr;
}

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    XMLGetConnectableFactory::add<core::Context>(&getConnectableInContext);
    // XMLGetConnectableFactory::add<core::BaseDataNode>(&getConnectableInDataNode);
    // XMLGetConnectableFactory::add<core::TaskNode>(&getConnectableInTaskNode);
    XMLGetConnectableFactory::add<core::BaseNodeContext>(&getConnectableInBaseNodeContext);
    XMLGetConnectableFactory::add<core::BaseNode>(&getConnectableInBaseNode);



    XMLGetConnectablePathFactory::add<core::Context>(&compute_path_from_context);
    XMLGetConnectablePathFactory::add<core::BaseNode>(&compute_path_from_node);
    XMLGetConnectablePathFactory::add<core::BaseConnectable>(&compute_path_from_connectable);

    XMLGetConnectablePathFactory::add<core::BaseDataNode>(&compute_path_from_datanode);

    XMLGetConnectablePathFactory::add<core::InputProxy>(&compute_path_from_proxy_input);
    XMLGetConnectablePathFactory::add<core::OutputProxy>(&compute_path_from_proxy_output);
}


//BlockNode
// std::string getPath(const std::string & n) const override {
//     return (m_context) ? m_context->getPath(std::string(getName()) + "." + n) : std::string(getName()) + "." + n;
// }

//GroupNode
// std::string getPath(const std::string & n) const override {
//     return (m_context) ? m_context->getPath(std::string(getName()) + "." + n) : std::string(getName()) + "." + n;
// }

//Context
// std::string getPath(const std::string & c) const override { return c; }

}
