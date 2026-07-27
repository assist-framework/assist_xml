#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/pylib/AssistPython.h>

namespace assist::dsl {

class PyParser : public BaseDSLParser {
public:

    bool write_dsl(std::ostream& ,const ast::AstElement * ,unsigned) override {
        return false;
    }

    bool doParse(ast::AstElement * ) override {
        pylib::AssistPython::executeCommand(getSource());
        return true;
    }

};

int regPythonGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<PyParser>("python");
int regPyGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<PyParser>("py");

}
