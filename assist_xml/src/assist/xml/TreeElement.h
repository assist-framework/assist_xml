#pragma once

#include <string>
#include <vector>
#include <set>
#include <memory>
#include <map>
#include <iostream>
#include <ostream>
#include <sstream>
#include <assist/core/model/InternalData.h>

namespace assist::core {

class BaseConnectable;

}

namespace assist::xml {

class RootTreeElement;

class BaseTreeElement {
    friend class RootTreeElement;
public:
    virtual ~BaseTreeElement() {}

    const std::string & Value() const { return m_value; }

protected:
    std::string m_value;
    RootTreeElement * m_root;

    BaseTreeElement(const std::string & v)
    : m_value(v)
    , m_root(NULL)
    {}

    inline void store_in_root(RootTreeElement * root);
};


class CommentTreeElement : public BaseTreeElement {
    friend class TreeElement;
private:
    CommentTreeElement(const std::string & s)
    : BaseTreeElement(s) {}
};

class NewLineTreeElement : public BaseTreeElement {
    friend class TreeElement;
private:
    NewLineTreeElement(const std::string& txt)
    : BaseTreeElement(txt) {}
};

class AttributeElement : public BaseTreeElement {
    friend class TreeElement;
private:
    AttributeElement(const std::string& txt,const std::string & a)
    : BaseTreeElement(txt)
    , m_attribute(a){}

protected:
    std::string m_attribute;

public:
    // // Conversion implicite vers std::string = retourne la valeur
    // operator std::string() const {
    //     return m_attribute;
    // }

    const std::string& get() const { return m_attribute; }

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

class TreeElement : public BaseTreeElement {
public:
    virtual ~TreeElement() {}

    std::vector<AttributeElement*> & attributes() { return m_attributes; }

    const std::vector<AttributeElement*> & attributes() const { return m_attributes; }

    AttributeElement* Attribute(const std::string & n) const {
        for (auto attr : m_attributes) {
            if (attr->m_value == n) // m_value contient le nom
                return attr;
        }
        return nullptr;
    }

    void delAttribute(const std::string & key) {
        for (auto it = m_attributes.begin(); it != m_attributes.end(); ++it) {
            if ((*it)->m_value == key) {
                m_attributes.erase(it);
                return;
            }
        }
    }

    std::vector<AttributeElement*>::iterator delAttribute(std::vector<AttributeElement*>::iterator & it) {
        return m_attributes.erase(it); // C++11+ returns next iterator
    }

    const std::vector<TreeElement*> & childs() const { return m_childs_elements; }

    const TreeElement * findFirstChild(const std::string & value) const {
        for (auto it=m_childs_elements.cbegin();it!=m_childs_elements.cend();it++) {
            if ((*it)->Value() == value)
                return (*it);
        }
        return NULL;
    }

    void removeChild(TreeElement * c) {
        for (unsigned i=0;i<m_childs_elements.size();i++) {
            if (m_childs_elements[i] == c) {
                m_childs_elements.erase(m_childs_elements.begin() + i);
                return;
            }
        }
    }

    template<class T>
    inline void setAttribute(const std::string & key,const T & v) {
        std::ostringstream ss;
        ss << v;
        addAttribute(key,ss.str());
    }

    template<class T>
    inline void getAttribute(const std::string & key,T & v) {
        auto attr = Attribute(key);
        if (!attr) return;

        std::string line = attr->get();
        std::stringstream ss(line);
        ss >> v;
    }

    TreeElement * createChild(const std::string & name) {
        TreeElement * child = new TreeElement(name);
        child->m_parent = this;
        m_childs_elements.push_back(child);
        m_all_childs.push_back(child);
        child->store_in_root(m_root);
        return child;
    }

    void addNewline(const std::string & str) {
        NewLineTreeElement * elmt = new NewLineTreeElement(str);
        m_all_childs.push_back(elmt);
        elmt->store_in_root(m_root);
    }

    void addComment(const std::string & str) {
        CommentTreeElement * elmt = new CommentTreeElement(str);
        m_all_childs.push_back(elmt);
        elmt->store_in_root(m_root);
    }

    void addAttribute(const std::string & name, const std::string & value) {
        auto attr = new AttributeElement(name, value);
        m_attributes.push_back(attr);
        // m_all_childs.push_back(attr);
        attr->store_in_root(m_root);
    }

    virtual RootTreeElement * getRoot() { return m_root; }

    void setValue(const std::string & v) { m_value = v; }

    TreeElement * getParent() { return m_parent; }

protected:
    std::vector<AttributeElement*> m_attributes;
    std::vector<TreeElement*> m_childs_elements;
    std::vector<BaseTreeElement*> m_all_childs;
    TreeElement * m_parent;

    TreeElement(const std::string & v)
    : BaseTreeElement(v)
    {}
};


class RootTreeElement : public TreeElement, public core::InternalData {
    friend class BaseTreeElement;
public:
    typedef std::shared_ptr<RootTreeElement> SPtr;

    static inline std::shared_ptr<RootTreeElement> create(const std::string & name) {
        RootTreeElement * res = new RootTreeElement(name);
        std::shared_ptr<RootTreeElement> sptr(res);
        res->m_root = res;
        res->m_parent = NULL;
        return sptr;
    }

    std::vector<BaseConnectionLoading::SPtr> & getConnections() { return m_connections; }

    void add_connection(BaseConnectionLoading::SPtr l) { m_connections.push_back(l); }

    void load_connections();

protected:

    void store_in_root(BaseTreeElement * e) {
        e->m_root = this;
        m_sptr.push_back(std::shared_ptr<BaseTreeElement>(e));
    }

private:
    RootTreeElement(const std::string & s) : TreeElement(s) {}

    std::vector<BaseConnectionLoading::SPtr> m_connections;
    std::vector<std::shared_ptr<BaseTreeElement> > m_sptr; // keep all elements in memory until root is alive (always except in reload)
};

inline void BaseTreeElement::store_in_root(RootTreeElement * root) {
    root->store_in_root(this);
}


}
