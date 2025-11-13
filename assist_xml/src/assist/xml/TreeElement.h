#pragma once

#include <string>
#include <vector>
#include <set>
#include <memory>
#include <map>
#include <iostream>
#include <ostream>
#include <sstream>

namespace assist::core {

class BaseConnectable;

}

namespace assist::xml {

class RootTreeElement;

class TreeElement {
public:
    virtual ~TreeElement() {}

    const std::string & Value() const { return m_value; }

    const std::map<std::string,std::string> & attributes() const { return m_attributes; }

    const char * Attribute(const std::string & n) const {
        auto it = m_attributes.find(n);
        if (it != m_attributes.cend()) {
            return it->second.c_str();
        }
        return NULL;
    }

    const std::vector<TreeElement*> & childs() const { return m_childs; }

    const TreeElement * findFirstChild(const std::string & value) const {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if ((*it)->Value() == value)
                return (*it);
        }
        return NULL;
    }

    void removeChild(TreeElement * c) {
        for (unsigned i=0;i<m_childs.size();i++) {
            if (m_childs[i] == c) {
                m_childs.erase(m_childs.begin() + i);
                m_childs_sptr.erase(m_childs_sptr.begin() + i);
                return;
            }
        }
    }

    inline void addAttribute(const std::string & n,const std::string & v) { m_attributes[n] = v; }

    void delAttribute(const std::string & key) {
        m_attributes.erase(key);
    }

    template<class T>
    inline void setAttribute(const std::string & key,const T & v) {
        std::ostringstream ss;
        ss << v;
        m_attributes[key] = ss.str();
    }

    template<class T>
    inline void getAttribute(const std::string & key,T & v) {
        if (!Attribute(key)) return;

        std::string line(Attribute(key));
        std::stringstream ss(line);
        ss >> v;
    }

    TreeElement * createChild(const std::string & name) {
        TreeElement * child = new TreeElement(name);
        child->m_root = m_root;
        child->m_parent = this;
        m_childs.push_back(child);
        m_childs_sptr.push_back(std::shared_ptr<TreeElement>(child));
        return child;
    }

    inline void addNewline();

    virtual RootTreeElement * getRoot() { return m_root; }

    void setValue(const std::string & v) { m_value = v; }

protected:
    std::string m_value;
    std::map<std::string,std::string> m_attributes;
    std::vector<TreeElement*> m_childs;
    std::vector<std::shared_ptr<TreeElement> > m_childs_sptr;

    RootTreeElement * m_root;
    TreeElement * m_parent;

    TreeElement(const std::string & v)
    : m_value(v)
    {}

};

class ConnectionLoadingElement : public TreeElement {
public:
    typedef std::shared_ptr<ConnectionLoadingElement> SPtr;

private:
    friend class BaseConnectionLoading;

    ConnectionLoadingElement()
    : TreeElement("ConnectionLoading") {}
};

class BaseConnectionLoading {
    friend class RootTreeElement;
public:
    typedef std::shared_ptr<BaseConnectionLoading> SPtr;

    BaseConnectionLoading()
    : m_loaded(false){}

    virtual bool load() = 0;

    virtual std::string toString() = 0;

    bool isLoaded() { return m_loaded; }

    static ConnectionLoadingElement::SPtr createFromLink(const std::string & val);

    static std::vector<std::string> splitLinks(const std::string& input);

    static inline std::string linkStr() { return "~"; }

    static std::string getPath(core::BaseConnectable * c);

protected:
   bool m_loaded;
};

class RootTreeElement : public TreeElement {
public:
    typedef std::shared_ptr<RootTreeElement> SPtr;

    static inline std::shared_ptr<RootTreeElement> create(const std::string & name) {
        RootTreeElement * res = new RootTreeElement(name);
        res->m_root = res;
        res->m_parent = NULL;
        return std::shared_ptr<RootTreeElement>(res);
    }

    std::vector<BaseConnectionLoading::SPtr> & getConnections() { return m_connections; }

    void add_connection(BaseConnectionLoading::SPtr l) { m_connections.push_back(l); }

//    bool connect_input(core::BaseConnectable * c, TreeElement * component);

//    bool connect_output(core::BaseConnectable * c, TreeElement * component);

//    bool save_input_links(core::BaseConnectable * c,TreeElement * component);

//    bool save_output_links(core::BaseConnectable * c,TreeElement * component);

    void load_connections();

private:
    RootTreeElement(const std::string & s) : TreeElement(s) {}

    std::vector<BaseConnectionLoading::SPtr> m_connections;
};

class CommentTreeElement : public TreeElement {
private:
    CommentTreeElement(const std::string & s) : TreeElement(s) {}
};

class NewLineTreeElement : public TreeElement {
    friend class TreeElement;
private:
    NewLineTreeElement() : TreeElement("") {}
};

void TreeElement::addNewline() {
    NewLineTreeElement * elmt = new NewLineTreeElement();
    elmt->m_root = m_root;
    elmt->m_parent = this;
    m_childs.push_back(elmt);
    m_childs_sptr.push_back(std::shared_ptr<TreeElement>(elmt));
}

template<>
inline void TreeElement::getAttribute<std::string>(const std::string & key,std::string & v) {
    if (!Attribute(key)) return;
    v = std::string(Attribute(key));
}

template<>
inline void TreeElement::setAttribute<std::string>(const std::string & key,const std::string & v) {
    m_attributes[key] = v;
}

}
