#include <assist/dsl/parser/DSL_SectionParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int sectionParser = GrammarParserRegistry::registerGrammarParser<SectionParser>("section");
int registeryParser = ast::AstParserRegistry::registerParser<SectionParser>("ts",".ts");

}
