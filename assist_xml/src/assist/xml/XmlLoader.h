#pragma once

#include <iostream>
#include <ostream>
#include <assist/ast/AstElement.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/ast/AstFactory.h>
#include <assist/ast/AstParser.h>
#include <assist/core/model/Context.h>

namespace assist::xml {

class XmlLoader : public ast::AstParser {
public:

    ast::AstRootElement::SPtr parse(std::istream& in) override;

    bool write(std::ostream& ss,const ast::AstRootElement * elmt) override;

};

}
