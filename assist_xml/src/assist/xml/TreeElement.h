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

    std::map<std::string,std::string> & attributes() { return m_attributes; }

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

    std::map<std::string,std::string>::iterator delAttribute(std::map<std::string,std::string>::iterator & it) {
        return m_attributes.erase(it); // C++11+ returns next iterator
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
        std::shared_ptr<TreeElement> sptr(child);
        child->m_root = m_root;
        child->m_parent = this;
        child->m_wptr = sptr;
        m_childs.push_back(child);
        m_childs_sptr.push_back(sptr);
        return child;
    }

    inline void addNewline();

    virtual RootTreeElement * getRoot() { return m_root; }

    void setValue(const std::string & v) { m_value = v; }

    std::weak_ptr<TreeElement> getWptr() { return m_wptr; }

    TreeElement * getParent() { return m_parent; }

protected:
    std::string m_value;
    std::map<std::string,std::string> m_attributes;
    std::vector<TreeElement*> m_childs;
    std::vector<std::shared_ptr<TreeElement> > m_childs_sptr;
    std::weak_ptr<TreeElement> m_wptr;

    RootTreeElement * m_root;
    TreeElement * m_parent;

    TreeElement(const std::string & v)
    : m_value(v)
    {}

};

class BaseConnectionLoading {
    friend class RootTreeElement;
public:
    typedef std::shared_ptr<BaseConnectionLoading> SPtr;

    BaseConnectionLoading()
    : m_loaded(false){}


    bool load_connection()  {
        error.str("");
        error.clear();
        error << "[ConnectionLoading] : ";
        m_loaded = load();
        return m_loaded;
    }

    bool isLoaded() { return m_loaded; }

    static std::vector<std::string> splitLinks(const std::string& input);

    static inline std::string linkStr() { return "~"; }

    static std::string getPath(core::BaseConnectable * c);

    std::string getError() { return error.str(); }

protected:    
   virtual bool load() = 0;

   bool m_loaded;
   std::stringstream error;
};

class RootTreeElement : public TreeElement {
public:
    typedef std::shared_ptr<RootTreeElement> SPtr;

    static inline std::shared_ptr<RootTreeElement> create(const std::string & name) {
        RootTreeElement * res = new RootTreeElement(name);
        std::shared_ptr<RootTreeElement> sptr(res);
        res->m_root = res;
        res->m_parent = NULL;
        res->m_wptr = sptr;
        return sptr;
    }

    std::vector<BaseConnectionLoading::SPtr> & getConnections() { return m_connections; }

    void add_connection(BaseConnectionLoading::SPtr l) { m_connections.push_back(l); }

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
    std::shared_ptr<TreeElement> sptr(elmt);
    elmt->m_root = m_root;
    elmt->m_parent = this;
    elmt->m_wptr = sptr;
    m_childs.push_back(elmt);
    m_childs_sptr.push_back(sptr);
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
