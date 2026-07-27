#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/xml/XmlLoader.h>

namespace assist::dsl {

class XMLParser : public BaseDSLParser {
public:

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned indent) override {
        xml::XmlLoader l;
        return l.write(os,elmt,indent);
    }

    bool doParse(ast::AstElement * root) override {
        xml::XmlLoader l;
        std::stringstream ss(getSource());
        return l.read(ss,root);
    }

};

int regXMLGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<XMLParser>("xml");

}
