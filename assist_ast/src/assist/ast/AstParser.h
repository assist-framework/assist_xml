#pragma once

#include <assist/ast/AstElement.h>
#include <assist/ast/AstFactory.h>
#include <memory>
#include <iostream>

namespace assist::ast {

class TreeIOWriteOptions : public core::InternalData {
public:
    RootAstElement::SPtr m_loaded_model;
    RootAstElement::SPtr m_loaded_view;
    bool m_write_incremental_model;

    TreeIOWriteOptions()
    : m_loaded_model(NULL)
    , m_loaded_view(NULL)
    , m_write_incremental_model(true)
    {}
};

class TreeIOParser {
public:

    virtual ~TreeIOParser() {}

    virtual RootAstElement::SPtr parse(std::istream& in) = 0;

    virtual bool write(std::ostream& ss,const RootAstElement * elmt) = 0;

};

using TreeIOParserSPtr=std::shared_ptr<TreeIOParser>;

class TreeIOParserRegistry {
public:

    static TreeIOParserSPtr getParserByName(const std::string & l);

    static TreeIOParserSPtr getParserByExt(const std::string & l);

    static TreeIOParserSPtr getParserByFilename(const std::string & l);

    template<class T>
    static int registerParser(const char * name,const char * ext) {
        internal_register(name,ext,[](){ return TreeIOParserSPtr(new T());});
        return 0;
    }

    static void save(const std::string & fn);

    static void load(const std::string & fn);

    static void setSave(std::function<void(const std::string&)> fn);

    static void setLoad(std::function<void(const std::string&)> fn);

    static RootAstElement::SPtr make_incremental(const RootAstElement::SPtr loaded,RootAstElement::SPtr new_root);

private:
    static void internal_register(const char * name,const char * ext,std::function<TreeIOParserSPtr()>f);

};

}
