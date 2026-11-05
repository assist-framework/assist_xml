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

    static const char * parser_name() { return "xml"; }

    static const char * parser_ext() { return ".flow;.view;.xml"; }

    const char * getName() const override { return parser_name(); }

    bool read(std::istream& in,ast::AstElement *root) override;

    // Parse a fragment containing multiple sibling SOFA elements in @xml.
    // Unlike read(), this does not discard the first component as a root.
    bool readFragment(std::istream& in, ast::AstSectionElement* section);

    // Preserve the real <Node> document root and its name/physics attributes.
    // The legacy read(AstSectionElement) intentionally strips that root.
    bool readDocumentWithRoot(std::istream& in, ast::AstSectionElement* section);

    bool write(std::ostream& ss,const ast::AstElement * elmt,unsigned indent) override;

    // An embedded @xml source may contain a real document root whose children
    // are exposed as section AST nodes. Keep that root when writing changes.
    bool writeWithSourceRoot(std::ostream& ss,const ast::AstElement * elmt,unsigned indent);

};

}
