#pragma once

#include <assist/core/model/links/Signals.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <string>
#include <cstring>
#include <tree_sitter/api.h>
#include <assist/core/ObjectFactory.h>
#include <assist/dsl/BaseParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

extern "C" const TSLanguage *tree_sitter_grammar_assist();

namespace assist::dsl {

class AssistParser : public BaseDSLParser {
public:

    static void writeNode(std::ostream& os,
                          const ast::AstNodeElement* node,
                          int indent = 0)
    {
        auto indentOut = [&]()
        {
            for (int i = 0; i < indent; ++i)
                os << "    ";
        };

        indentOut();

        os << node->getClassName();

        if (!node->getTemplateName().empty())
            os << "<" << node->getTemplateName() << ">";

        os << ": " << node->getNamespaceName();

        os << "\n";

        //----------------------------------------------------
        // values
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->hasValue())
                continue;

            indentOut();
            os << "." << name << " = " << attr->getValue() << "\n";
        }

        //----------------------------------------------------
        // connections
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            for (const auto& c : attr->getConnectionPaths())
            {
                indentOut();

                os << "." << name << " ~ " << c.path_node;

                if (!c.node_attribute.empty())
                    os << "." << c.node_attribute;

                os << "\n";
            }
        }

        //----------------------------------------------------
        // proxy in
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isInProxyExport())
                continue;

            indentOut();
            os << "." << name << " < " << attr->getInProxyExport() << "\n";
        }

        //----------------------------------------------------
        // proxy out
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isOutProxyExport())
                continue;

            indentOut();
            os << "." << name << " > " << attr->getOutProxyExport() << "\n";
        }

        //----------------------------------------------------
        // multiplex in
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isInMultiplexExport())
                continue;

            indentOut();
            os << "." << name << " { " << attr->getInMultiplexExport() << "\n";
        }

        //----------------------------------------------------
        // multiplex out
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isOutMultiplexExport())
                continue;

            indentOut();
            os << "." << name << " } " << attr->getOutMultiplexExport() << "\n";
        }

        //----------------------------------------------------
        // children
        //----------------------------------------------------

        for (const auto& child : node->getChilds())
        {
            if (auto n = child->is<ast::AstNodeElement>())
            {
                os << "\n";
                writeNode(os, n, indent + 1);
            }
        }
    }

    bool write(std::ostream& os, const ast::AstElement* ast) override
    {
        auto root = ast->is<ast::AstRootElement>();
        if (!root)
            return false;

        for (const auto& plugin : root->getPlugins())
            os << plugin << ",\n";

        if (!root->getPlugins().empty())
            os << "\n";

        for (const auto& child : root->getChilds())
        {
            if (auto node = child->is<ast::AstNodeElement>())
            {
                writeNode(os, node);
                os << "\n";
            }
        }

        return true;
    }


    bool doParse(ast::AstElement * ast) override {
        auto ast_root = ast->as<ast::AstNodeContainer>();
        if (! ast_root) return false;

        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_assist());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,getSource(),sourceSize());
        TSNode root = ts_tree_root_node(tree);

//        std::cout << ts_node_string(root) << std::endl;;

        bool res = parseRoot(root,ast_root);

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
    bool parseRoot(TSNode node,ast::AstNodeContainer * ast_root) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            auto type = ts_node_type(child);
            if(strcmp(type,"assist_entry")==0) { parseEntry(child,ast_root); }
            else std::cerr << "[AssistParser] Cannot parse " << type << ", expected assist_entry " << std::endl;
        }

        return true;
    }

    void parseEntry(TSNode node,ast::AstNodeContainer * ast) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            auto type = ts_node_type(child);

            if(strcmp(type,"node")==0) { parseNode(child,ast); }
            else if(strcmp(type,"data")==0) { parseNode(child,ast); }
            else if(strcmp(type,"connection")==0) { parseConnection(child,ast); }
            else if(strcmp(type,"comment")==0) { parseComment(child,ast); }
            else if(strcmp(type,"newline")==0) { parseNewline(child,ast); }
            else std::cerr << "[AssistParser] Canntot parse entry " << type << ", expected [node|data|bloc|connection]" << std::endl;
        }
    }

    inline std::string remove_delim(const std::string & s) {
        return s;
    }

    void parseAttributeSet(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto value = text(field(node, "value"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setValue(value);

        elmt->addAttribute(attr);
    }

    void parseAttributeConnection(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));

        auto path_dsl = field(node, "path");
        auto path_node = text(field(path_dsl, "path_node"));

        auto attr = ast::AstAttribute::create(attribute);

        auto path_attr_node = field(path_dsl, "path_attribute");
        if (ts_node_is_null(path_attr_node)) attr->addConnectionPath({path_node,""});
        else attr->addConnectionPath({path_node,text(path_attr_node)});

        elmt->addAttribute(attr);
    }

    void parseAttributeProxyIn(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setInProxyExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributeProxyOut(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setOutProxyExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributePlexIn(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setInMultiplexExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributePlexOut(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setOutMultiplexExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseTextField(ast::AstNodeElement* elmt, TSNode node) {
        std::string parser;
        auto parser_node = field(node, "parser");
        if (!ts_node_is_null(parser_node)) parser = text(parser_node);

        auto raw_content = text(field(node, "raw_content"));

        std::shared_ptr<BaseDSLParser> p;
        if (parser.empty()) p = std::make_shared<AssistParser>();
        else p = GrammarParserRegistry::getParser(parser);

        if (!p) std::cerr << "[DSL] No parser found for parser '" << parser << "'" << std::endl;
        else p->read(raw_content.c_str(), elmt);
    }

    void parseNodeArguments(ast::AstNodeElement* elmt, TSNode node) {
        auto type = ts_node_type(node);

        if (strcmp(type, "attribute_set") == 0) parseAttributeSet(elmt, node);
        else if (strcmp(type, "attribute_connection") == 0) parseAttributeConnection(elmt, node);
        else if (strcmp(type, "attribute_proxy_in") == 0) parseAttributeProxyIn(elmt, node);
        else if (strcmp(type, "attribute_proxy_out") == 0) parseAttributeProxyOut(elmt, node);
        else if (strcmp(type, "attribute_plex_in") == 0) parseAttributePlexIn(elmt, node);
        else if (strcmp(type, "attribute_plex_out") == 0) parseAttributePlexOut(elmt, node);
        else if (strcmp(type, "text_field") == 0) parseTextField(elmt, node);
        else std::cerr << "[DSL] Cannot parse field " << type << std::endl;
    }

    void parseNode(TSNode node,ast::AstNodeContainer * ast_root) {
        auto node_type = field(node,"type");

        auto class_name = field(node_type,"class");
        std::string className = text(class_name);

        std::string templateName;        
        if (!ts_node_is_null(field(node_type,"template"))) templateName = text(field(node_type,"template"));

        std::string namespaceName;
        uint32_t count_type = ts_node_child_count(node_type);
        for (uint32_t i = 0; i < count_type; i++) {
            TSNode child = ts_node_child(node_type, i);
            auto type = ts_node_type(child);
            if (strcmp(type,"namespace")==0) {
                if (! namespaceName.empty()) namespaceName += "::";
                namespaceName += text(child);
            }
        }

        auto ast_node = ast::AstNodeElement::create(className);
        ast_node->setTemplalte(templateName);
        ast_node->setNamespace(namespaceName);

        auto attr_name = ast::AstAttribute::create("name");
        attr_name->setValue(text(field(node,"identifier")));
        ast_node->addAttribute(attr_name);

        uint32_t count = ts_node_child_count(node);
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_child(node, i);
            auto type = ts_node_type(child);
            if (strcmp(type,"attribute_modifier")==0) {
                parseNodeArguments(ast_node.get(),ts_node_child(child, 0));
            }
        }

        ast_root->addChild(ast_node);
    }

    void parseComment(TSNode node,ast::AstParamContainer * ast) {
//        std::cout << "Comment:" << text(node) << std::endl;
    }

    void parseNewline(TSNode node,ast::AstParamContainer * ast) {
//        std::cout << "Ceci est une newline" << std::endl;
    }

    void parseConnection(TSNode node,ast::AstParamContainer * ast) {
//        std::cout << "PARSE CONNECTION" << std::endl;
    }

};




}

