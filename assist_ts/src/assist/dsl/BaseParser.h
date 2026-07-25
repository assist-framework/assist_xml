#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/ast/AstParser.h>
#include <tree_sitter/api.h>
#include <string>

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class BaseDSLParser : public ast::AstParser {
public:

    virtual bool doParse(ast::AstElement * root) = 0;

    bool read(const std::string & str,ast::AstElement * root) {
        setSource(str);
        return doParse(root);
    }

    bool read(std::istream& in,ast::AstElement * elmt) {
        std::ostringstream oss;
        oss << in.rdbuf();
        return read(oss.str(),elmt);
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

private:
    std::string m_source;
};

}

