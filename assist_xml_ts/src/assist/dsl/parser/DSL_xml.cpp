#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/xml/XmlLoader.h>

namespace assist::dsl {

class XMLParser : public BaseDSLParser {
public:

    virtual ~XMLParser() {}

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned indent) override {
        xml::XmlLoader l;
        return l.write(os,elmt,indent);
    }

    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL XML] No source text provided" << std::endl;
            return false;
        }

        xml::XmlLoader l;
        std::stringstream ss(section->getSourceText());
        return l.read(ss,section);
    }

};

int regXMLGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<XMLParser>("xml");

}
