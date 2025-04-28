#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseConnectable {



// bool BaseConnectable::doSaveConnection(core::helper::TreeElement::SPtr connection, BaseConnectable * c, const std::string & prefix, std::string type) {
//     core::BaseNode * node = NULL;

//     if (auto p = dynamic_cast<core::BaseDataNode*>(c)) node = p;
//     else if (auto p = dynamic_cast<core::BaseDataLinkIn*>(c)) node = dynamic_cast<core::BaseNode *>(p->getOwner());
//     else if (auto p = dynamic_cast<core::BaseDataLinkOut*>(c)) node = dynamic_cast<core::BaseNode *>(p->getOwner());
//     else if (auto p = dynamic_cast<core::BaseDataLinkInOut*>(c)) node = dynamic_cast<core::BaseNode *>(p->getOwner());
//     else if (auto p = dynamic_cast<core::BaseSignalIn*>(c)) node = dynamic_cast<core::BaseNode *>(p->getOwner());
//     else if (auto p = dynamic_cast<core::BaseSignalOut*>(c)) node = dynamic_cast<core::BaseNode *>(p->getOwner());
//     else if (auto p = dynamic_cast<core::BaseDataListInput*>(c)) node = dynamic_cast<core::BaseNode *>(p->getOwner());
//     else {
//         std::cerr << "Error cannt cast owner to node ==> cannot save connection " << std::endl;
//         return false;
//     }

//     if (! node) {
//         std::cerr << "Error cannot cast owner to node ==> cannot save connection " << std::endl;
//         return false;
//     }

//     //    connection->setAttribute(prefix + "_id", node->getId());
//     connection->setAttribute(prefix + "_pin", c->getName());
//     connection->setAttribute(prefix + "_type", type);

//     return true;
// }

// void BaseConnectable::save_connection(core::helper::TreeElement::SPtr parent) {
//     std::vector<BaseConnectable *> in;
//     getInputs(in);
//     for (unsigned i=0;i<in.size();i++) {
//         helper::TreeElement::SPtr connection = helper::TreeElement::create("Connection");
//         if (doSaveConnection(connection, this, "src", "INPUT") && doSaveConnection(connection, in[i], "dst", "OUTPUT"))
//             parent->insertEndChild(connection);
//     }

//     std::vector<BaseConnectable *> out;
//     getOutputs(out);
//     for (unsigned i=0;i<out.size();i++) {
//         helper::TreeElement::SPtr connection = helper::TreeElement::create("Connection");
//         if (doSaveConnection(connection, this, "src", "OUTPUT") && doSaveConnection(connection, out[i], "dst", "INPUT"))
//             parent->insertEndChild(connection);
//     }
// }

static void save(core::BaseConnectable * c, core::helper::TreeElement::SPtr component) {
    std::cout << "SAVE CONNECTABLE" << std::endl;
    std::cout << "POPO : " << c->getName() << std::endl;


    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            if (i>0) link+=" ";
            link += inputs[i]->getPath();
        }
        component->setAttribute(c->getName(),link);
    }

    std::vector<core::BaseConnectable*> outputs;
    c->getOutputs(outputs);
    if (outputs.size()) {
        std::string link;
        for (unsigned i=0;i<outputs.size();i++) {
            if (i>0) link+=" ";
            link += outputs[i]->getPath();
        }
        component->setAttribute(c->getName(),link);
    }
}

static void load(core::BaseConnectable * c, core::helper::TreeElement::SPtr parent) {
    if (! parent->Attribute(c->getName())) return;
    std::cerr << "CANNOT LOAD BaseConnectable " << c->getName() << std::endl;
}

int res = XMLFactory::add<core::BaseConnectable>(&save,&load);

}



// namespace assist::xml::BaseDataContainer {

// static void save(core::BaseDataContainer * c, core::helper::TreeElement::SPtr component) {

// }

// static void load(core::BaseDataContainer * c, core::helper::TreeElement::SPtr parent) {
//     std::cerr << "LOAD BaseDataContainer " << std::endl;
// }

// int res = XMLFactory::add<core::BaseDataContainer>(&save,&load);

// }
