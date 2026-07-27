#include <assist/dsl/parser/DSL_DslParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int dslParser = GrammarParserRegistry::registerGrammarParser<DSLParser>("dsl");

}
