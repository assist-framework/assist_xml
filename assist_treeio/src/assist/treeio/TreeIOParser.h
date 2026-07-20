#pragma once

#include <assist/treeio/TreeElement.h>
#include <assist/treeio/TreeIOFactory.h>
#include <memory>
#include <iostream>

namespace assist::treeio {

class TreeIOWriteOptions : public core::InternalData {
public:
    RootTreeElement::SPtr m_loaded_model;
    RootTreeElement::SPtr m_loaded_view;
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

    virtual RootTreeElement::SPtr parse(std::istream& in) = 0;

    virtual bool write(std::ostream& ss,const RootTreeElement * elmt) = 0;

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

    static treeio::RootTreeElement::SPtr make_incremental(const RootTreeElement::SPtr loaded,RootTreeElement::SPtr new_root);

private:
    static void internal_register(const char * name,const char * ext,std::function<TreeIOParserSPtr()>f);

};

}
