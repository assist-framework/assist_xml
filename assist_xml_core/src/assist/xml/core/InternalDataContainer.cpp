#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/Context.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XMLInternalDataLoading.h>

namespace assist::xml::InternalDataContainer {

static void save(core::InternalDataContainer * c, core::helper::TreeElement::SPtr parent) {
    assist::core::helper::TreeElement::SPtr root = assist::core::helper::TreeElement::create("Root");
    for (auto it=c->cbegin();it!=c->cend();it++) {
        core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(it->second->getClassName());
        xml::XMLFactory::getRoot()->save(it->second.get(),typeid(*it->second.get()),component);
        root->insertEndChild(component);
    }
    parent->insertEndChild(root);
}

static void load(core::InternalDataContainer * c, core::helper::TreeElement::SPtr parent) {
    XMLInternalDataLoading::SPtr loader(new XMLInternalDataLoading(parent));

    for (auto it=c->cbegin();it!=c->cend();it++) {
        auto ptr = it->second.get();
        loader->initFromXML(ptr,typeid(*it->second.get()));
    }

    c->setInternalDataLoading(loader);
}

int res = XMLFactory::add<core::InternalDataContainer>(&save,&load);

}

