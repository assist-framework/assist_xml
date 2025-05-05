#include <iostream>
#include <assist/core/helper/Scheduler.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlCompatibility.h>

namespace assist::xml {


class Nogroup_Compatibility : public XMLCompatibility {
public:
    typedef std::shared_ptr<Nogroup_Compatibility> SPtr;


    core::helper::TreeElement::SPtr convert_model(core::helper::TreeElement::SPtr loaded) override {

        //write:
        //auto res = core::helper::TreeElement::create("DataNode"); // create a tree
        //auto rt = core::helper::TreeElement::create(loaded->Value()); // create a tree
        //rt->addAttribute("dst_type","OUTPUT")

        //auto c = core::helper::TreeElement::create(...)
        //rt->insertEndChild(c);


        //read
        //loaded->Value() // get name of tree elem
        //loaded->attributes()  ==> map<string,string>
        //loaded->childs() ==> vector<core::helper::TreeElement::SPtr>
        for (unsigned i=0;i<loaded->childs().size();i++) {
            std::cout << loaded->childs()[i]->Value() << std::endl;
        }
        return loaded;
    }

    core::helper::TreeElement::SPtr convert_view(core::helper::TreeElement::SPtr loaded) override {
        return loaded;
    }


};

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    assist::xml::CompatibilityFactory::create_compatibility<Nogroup_Compatibility>();
}



}
