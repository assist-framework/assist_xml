#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/ast/AstParser.h>
#include <tree_sitter/api.h>
#include <string>

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class BaseDSLParser {
public:

    virtual bool write_dsl(std::ostream& ss,const ast::AstElement * elmt, unsigned indent) = 0;

    virtual bool doParse(ast::AstElement * root) = 0;

    bool read_dsl(const std::string & str,ast::AstElement * root) {
        setSource(str);
        return doParse(root);
    }

    void setSource(const char * source) { m_source = source; }

    void setSource(const std::string & source) { m_source = source; }

    const char * getSource() { return m_source.c_str(); }

    unsigned sourceSize() { return m_source.size(); }

    std::string text(TSNode node) {
        if(ts_node_is_null(node)) return "";
        uint32_t a = ts_node_start_byte(node);
        uint32_t b = ts_node_end_byte(node);
        return std::string(getSource()+a,b-a);
    }

    TSNode field(TSNode node,const char *name) {
        return ts_node_child_by_field_name(node,name,strlen(name));
    }


    static void write_indent(std::ostream& os, int indent)
    {
        for (int i = 0; i < indent; ++i)
            os << "    ";
    }

private:
    std::string m_source;
};

}

