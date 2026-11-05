#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/xml/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>

#include <fstream>

namespace assist::dsl {

namespace {

std::string trim(std::string value)
{
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return {};

    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

std::string xmlFileReference(const std::string& source)
{
    auto value = trim(source);
    if (value.rfind("file:", 0) != 0)
        return {};

    value = trim(value.substr(5));

    const auto newline = value.find_first_of("\r\n");
    if (newline != std::string::npos)
        value = trim(value.substr(0, newline));

    if (value.size() >= 2 &&
        ((value.front() == '"' && value.back() == '"') ||
         (value.front() == '\'' && value.back() == '\'')))
    {
        value = value.substr(1, value.size() - 2);
    }

    return value;
}

} // namespace

class XMLParser : public BaseDSLParser {
public:

    virtual ~XMLParser() {}

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned indent) override {
        xml::XmlLoader l;
        const auto* section = elmt->is<ast::AstSectionElement>();
        if (section && section->hasSourceText()) {
            const std::string& raw = section->getSourceText();
            const std::string sourceText = trim(raw);
            const bool completeDocument = sourceText.rfind("<?xml", 0) == 0;
            const bool fileReference = !xmlFileReference(raw).empty();

            // A source-backed empty runtime section must not erase the original
            // embedded SOFA tree. This also preserves XML-only directives.
            if (section->getChilds().empty() || fileReference) {
                os << raw;
                if (raw.empty() || raw.back() != '\n') os << '\n';
                return true;
            }

            auto source = ast::AstSectionElement::create(section->getSectionName());
            std::istringstream input(raw);
            const bool parsed = completeDocument
                ? l.read(input,source.get()) : l.readFragment(input,source.get());
            if (parsed) {
                std::ostringstream before, after;
                if (l.write(before,source.get(),0) && l.write(after,section,0)
                    && before.str() == after.str()) {
                    os << raw;
                    if (raw.empty() || raw.back() != '\n') os << '\n';
                    return true;
                }
            }

            // A document has a source <Node> root; a fragment has only the
            // explicitly written siblings and must not gain an extra <Node>.
            if (completeDocument) return l.writeWithSourceRoot(os,elmt,indent);
        }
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

        const auto file = xmlFileReference(section->getSourceText());
        if (!file.empty()) {
            const auto path = core::helper::FileRepository::getFullPath(file);
            if (path.empty()) {
                std::cerr << "[DSL XML] Cannot resolve referenced XML file '"
                          << file << "'" << std::endl;
                return false;
            }

            std::ifstream in(path);
            if (!in) {
                std::cerr << "[DSL XML] Cannot open referenced XML file '"
                          << path << "'" << std::endl;
                return false;
            }

            return l.readDocumentWithRoot(in,section);
        }

        const auto source = trim(section->getSourceText());
        if (source.rfind("file:", 0) == 0) {
            std::cerr << "[DSL XML] Empty file reference" << std::endl;
            return false;
        }

        std::stringstream ss(section->getSourceText());
        // Inline @xml is a fragment, unlike file: references to complete XML
        // documents. A single-root parser silently loses sibling components.
        if (source.rfind("<?xml", 0) == 0)
            return l.readDocumentWithRoot(ss,section);
        return l.readFragment(ss,section);
    }

};

int regXMLGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<XMLParser>("xml");

}
