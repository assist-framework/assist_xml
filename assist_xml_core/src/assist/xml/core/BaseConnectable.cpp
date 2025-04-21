#include <assist/core/model/Base.h>
#include <assist/xml/XMLFactory.h>

namespace assist::xml::BaseConnectable {

static void save(core::BaseConnectable * c, core::helper::TreeElement::SPtr component) {
    std::vector<core::BaseConnectable*> inputs;
    c->getInputs(inputs);
    if (inputs.size()) {
        std::string link;
        for (unsigned i=0;i<inputs.size();i++) {
            link = link + "@" + /*inputs[i]->getName() + "." + */inputs[i]->getName() + " ";
        }
        component->setAttribute(c->getName(),link);
    }
}

static void load(core::BaseConnectable * c, core::helper::TreeElement::SPtr parent) {

}

int res = XMLFactory::add<core::BaseConnectable>(&save,&load);

}

