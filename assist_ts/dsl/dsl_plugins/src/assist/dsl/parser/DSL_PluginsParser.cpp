#include <assist/dsl/parser/DSL_PluginsParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int pluginsParser = GrammarParserRegistry::registerGrammarParser<PluginsParser>("plugins");

}
