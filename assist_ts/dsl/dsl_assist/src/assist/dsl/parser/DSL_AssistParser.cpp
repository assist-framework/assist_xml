#include <assist/dsl/parser/DSL_AssistParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int assistParser = GrammarParserRegistry::registerGrammarParser<AssistParser>("assist");

}
