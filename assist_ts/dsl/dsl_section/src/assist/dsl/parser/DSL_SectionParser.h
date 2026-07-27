#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/dsl/BaseParser.h>
#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/dsl/parser/DSL_PluginsParser.h>
#include <assist/dsl/parser/DSL_AssistParser.h>

extern "C" const TSLanguage *tree_sitter_grammar_section();

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class SectionParser : public BaseDSLParser, public ast::AstParser {
public:

    static const char * parser_name() { return "ts"; }

    static const char * parser_ext() { return ".ts"; }

    const char * getName() const override { return parser_name(); }

    bool read(std::istream& in,ast::AstElement * elmt) override {
        std::ostringstream oss;
        oss << in.rdbuf();
        return read_dsl(oss.str(),elmt);
    }

    bool write(std::ostream& ss,const ast::AstElement * elmt,unsigned indent) override {
        return write_dsl(ss,elmt,indent);
    }

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned indent) override {
        auto root = elmt->is<ast::AstRootElement>();
        if (!root) return false;

        PluginsParser plugins;
        AssistParser assist;

        os << "@plugins:" << std::endl;
        plugins.write_dsl(os,elmt,indent);
        os << std::endl;

        os << "@assist:" << std::endl;
        for (auto s : root->getSections()) {
            if (s->getSectionName().empty() || s->getSectionName() == "assist") {
                assist.write_dsl(os,s.get(),indent);
            }
        }

        // for (auto s : root->getSections()) {
        //     if (s->getSectionName().size() && s->getSectionName() != "assist") {
        //         os << "@assist:" << std::endl;
        //         assist.write_dsl(os,s.get(),indent);
        //     }
        // }

        return true;
    }

    bool doParse(ast::AstElement * ast_root) override {
        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_section());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,getSource(),sourceSize());
        TSNode root = ts_tree_root_node(tree);

        bool res = parseSection(root,ast_root);

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

    bool parseSection(TSNode node, ast::AstElement * ast_root) {
        auto root = ast_root->is<ast::AstRootElement>();
        if (!root) return false;

        uint32_t count = ts_node_named_child_count(node);

        bool res = true;
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_named_child(node, i);
            const char *type = ts_node_type(child);

            if (strcmp(type, "section") == 0) {
                TSNode nameNode = ts_node_child_by_field_name(child,"name",strlen("name"));
                TSNode contentNode = ts_node_child_by_field_name(child,"content",strlen("content"));
                std::string name = text(nameNode);

                if (!ts_node_is_null(contentNode)) {
                    std::string content = text(contentNode);

                    parse_assist_section(name,content,root);
                }
            }
        }

        return res;
    }

    bool parse_assist_section(const std::string & section_name,const std::string & content,ast::AstRootElement * ast_root) {
        auto parser = GrammarParserRegistry::getParser(section_name);
        if (parser == NULL) {
            std::cerr << "[SECTION PARSER] error cannot find parser for section " << section_name << std::endl;
            return false;
        }
        parser->setSource(content);

        auto section = ast::AstSectionElement::create(section_name);
        if (parser->doParse(section.get())) {
            ast_root->addSection(section);
            return true;
        }
        return false;
    }

};

}
