#pragma once

#include <assist/core/model/links/Signals.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/dsl/AssistASTRegistry.h>
#include <assist/dsl/BaseParser.h>
#include <string>
#include <cstring>

extern "C" const TSLanguage *tree_sitter_grammar_dsl();

namespace assist::dsl {

class DSLParser : public BaseDSLParser {
public:

    bool write_dsl(std::ostream& ,const ast::AstElement * ,unsigned ) override {
        return false;
    }

    bool doParse(ast::AstElement * ast_root) override {
        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_dsl());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,getSource(),sourceSize());
        TSNode root = ts_tree_root_node(tree);

        bool res = parseDSL(root,ast_root);

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

private:
    //----------------------------------------------------------
    // Input / Output
    //----------------------------------------------------------

    std::vector<std::string> parseReference(TSNode node) {
        std::vector<std::string> r;

        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            r.push_back(text(child));
        }

        return r;
    }

    //----------------------------------------------------------
    // DSL
    //----------------------------------------------------------
    bool parseDSL(TSNode node,ast::AstElement * ast_root) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode statement = ts_node_named_child(node,i);
            TSNode child = ts_node_named_child(statement,0);

            if(strcmp(ts_node_type(child),"assignment")==0) {
                auto expr = parseExpressionStatement(child);
                if (expr) Program::getProgram().expressions.push_back(std::move(expr));
            }
        }

        return true;
    }

    ValuePtr parseValue(TSNode node) {
        const char *type = ts_node_type(node);
        if(strcmp(type,"identifier")==0) return IdValue::make(text(node));
        else if(strcmp(type,"string")==0) return StringValue::make(text(node));
        else if(strcmp(type,"number")==0)  return NumberValue::make(text(node));
        else if(strcmp(type,"boolean")==0)  return BoolValue::make(text(node));
        else if(strcmp(type,"reference")==0) return RefValue::make(text(field(node,"identifier")),
                                                                                 text(field(node,"attribue")));
        else if(strcmp(type,"list")==0) {
            auto list = ListValue::make();

            uint32_t n = ts_node_named_child_count(node);
            for(uint32_t i=0;i<n;i++) {
                TSNode list_e = ts_node_named_child(node,i);
                list->addElement(parseValue(list_e));
            }

            return list;
        }

        std::cerr << "[DSL] Cannot parse argument" << std::endl;
        return NULL;
    }

    ExpressionPtr parseExpressionStatement(TSNode node) {
        TSNode valueNode = field(node,"value");

        if(strcmp(ts_node_type(valueNode),"literal_value")==0) {
            valueNode = ts_node_named_child(valueNode,0);
        }

        auto expr = parseExpression(valueNode);

        TSNode variable = field(node,"variable");
        if(! ts_node_is_null(variable)) {
            expr->variable = text(variable);
        }

        return expr;
    }

    ExpressionPtr parseExpression(TSNode node) {
        if(strcmp(ts_node_type(node),"literal_value")==0)
            node = ts_node_named_child(node,0);

        if(strcmp(ts_node_type(node),"call")==0)
            return parseCallExpression(node);

        if(strcmp(ts_node_type(node),"type_identifier")==0)
            return parseTypeExpression(node);

        auto e = ValueExpression::make();
        e->value = parseValue(node);
        return e;
    }

    ExpressionPtr parseTypeExpression(TSNode node) {
        auto e = TypeExpression::make();
        e->type.classname = text(field(node,"classname"));
        e->type.templatename = text(field(node,"templatename"));
        return e;
    }

    ExpressionPtr parseCallExpression(TSNode node) {
        auto e = CallExpression::make();

        TSNode function = field(node,"function");

        if(ts_node_is_null(function)) {
            std::cout << "[DSL] ERROR no function field" << std::endl;
            return e;
        }

        e->function = text(function);

        TSNode args = ts_node_child_by_field_name(node,"arguments",strlen("arguments"));

        if(!ts_node_is_null(args)) {
            uint32_t n = ts_node_named_child_count(args);

            for(uint32_t i=0;i<n;i++) {
                addArgument(e.get(),ts_node_named_child(args,i));
            }
        }

        return e;
    }

    void addArgument(CallExpression * e, TSNode node) {
        TSNode child = ts_node_named_child(node,0);

        const char *type = ts_node_type(child);

        if(strcmp(type,"named_argument")==0) {
            e->add_named_argument(text(field(child,"name")),parseExpression(field(child,"value")));
        } else if(strcmp(type,"regular_argmunent")==0) {
            e->add_regular_argument(text(child));
        }
    }
};




}

