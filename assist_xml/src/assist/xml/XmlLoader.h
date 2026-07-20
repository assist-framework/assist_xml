#pragma once

#include <iostream>
#include <ostream>
#include <assist/treeio/TreeElement.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/treeio/TreeIOFactory.h>
#include <assist/treeio/TreeIOParser.h>
#include <assist/core/model/Context.h>

namespace assist::xml {

class XmlLoader : public treeio::TreeIOParser {
public:

    treeio::RootTreeElement::SPtr parse(std::istream& in) override;

    bool write(std::ostream& ss,const treeio::RootTreeElement * elmt) override;

};

}
