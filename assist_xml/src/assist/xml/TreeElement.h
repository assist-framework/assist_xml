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
#include <assist/core/model/Base.h>

namespace assist::core {

class BaseConnectable;

}

namespace assist::xml {

class RootTreeElement;

class AttributeElement;
class NewLineTreeElement;
class CommentTreeElement;
class NodeTreeElement;

template <typename T>
struct Range {
    struct iterator {
        T* const* ptr = nullptr;     // pointeur courant dans le vecteur
        T* const* end_ptr = nullptr; // fin
        bool includeBinded = false;  // doit-on inclure les éléments bindés ?

        iterator(T* const* p = nullptr, T* const* e = nullptr, bool include = false)
            : ptr(p), end_ptr(e), includeBinded(include)
        {
            skipBinded();
        }

        void skipBinded() {
            while(ptr != end_ptr && !includeBinded && (*ptr)->getBind() != NULL) {
                ++ptr;
            }
        }

        bool operator!=(const iterator& other) const { return ptr != other.ptr; }

        iterator& operator++() {
            ++ptr;
            skipBinded();
            return *this;
        }

        T* operator*() const { return *ptr; }
    };

    T* const* begin_ptr = nullptr;
    T* const* end_ptr = nullptr;
    bool includeBinded = false;

    Range() = default;

    Range(std::vector<T*>& vec, bool include = false)
        : begin_ptr(vec.empty() ? nullptr : vec.data()),
          end_ptr(vec.empty() ? nullptr : vec.data() + vec.size()),
          includeBinded(include)
    {}

    iterator begin() const { return iterator(begin_ptr, end_ptr, includeBinded); }
    iterator end() const { return iterator(end_ptr, end_ptr, includeBinded); }
};



class TreeElement {
    friend class RootTreeElement;
    friend class NodeTreeElement;
public:

    virtual ~TreeElement() {}

    const std::string & Value() const { return m_value; }

    void bind(assist::core::Base * b) { m_binded = b; }

    virtual AttributeElement* Attribute(const std::string & ) const { return NULL; }

    RootTreeElement * getRoot() { return m_root; }

    virtual AttributeElement * addAttribute(const std::string & , const std::string & ) {
        std::cerr << "[XML] error: addAttribute shoud only be called on NodeElements " << std::endl;
        return NULL;
    }

    virtual NodeTreeElement * addChild(const std::string & ) {
        std::cerr << "[XML] error: addChild shoud only be called on NodeElements " << std::endl;
        return NULL;
    }

    virtual NewLineTreeElement * addNewLine() {
        std::cerr << "[XML] error: addText shoud only be called on NodeElements " << std::endl;
        return NULL;
    }

    virtual CommentTreeElement * addComment(const std::string & ) {
        std::cerr << "[XML] error: addComment shoud only be called on NodeElements " << std::endl;
        return NULL;
    }

    virtual Range<TreeElement> all_childs(bool includeBinded = false) { return Range<TreeElement>(); }

    virtual Range<AttributeElement> attributes(bool includeBinded = false) { return Range<AttributeElement>(); }

    virtual Range<NodeTreeElement> childs(bool  = false) { return Range<NodeTreeElement>(); }

    assist::core::Base * getBind() { return m_binded; }

    TreeElement * getParent() { return m_parent; }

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
protected:
    std::string m_value;
    RootTreeElement * m_root;
    TreeElement * m_parent;
    assist::core::Base * m_binded;

    TreeElement(const std::string & v, TreeElement * p, RootTreeElement * r)
    : m_value(v)
    , m_root(r)
    , m_parent(p)
    , m_binded(NULL)
    {
        store_in_root(m_root);
    }

    inline void store_in_root(RootTreeElement * root);
};

class CommentTreeElement : public TreeElement {
    friend class TreeElement;
    friend class NodeTreeElement;
private:
    CommentTreeElement(const std::string & s, TreeElement * p, RootTreeElement * r)
    : TreeElement(s,p,r) {}
};

class NewLineTreeElement : public TreeElement {
    friend class TreeElement;
    friend class NodeTreeElement;
private:
    NewLineTreeElement(TreeElement * p, RootTreeElement * r)
    : TreeElement("NewLine",p,r) {}
};

class AttributeElement : public TreeElement {
    friend class TreeElement;
    friend class NodeTreeElement;
private:
    AttributeElement(const std::string& txt,const std::string & a, TreeElement * p, RootTreeElement * r)
    : TreeElement(txt,p,r)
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

class NodeTreeElement : public TreeElement {
public:
    virtual ~NodeTreeElement() {}

    const std::vector<NodeTreeElement*> & childs() const { return m_childs_elements; }

    AttributeElement* Attribute(const std::string & n) const override {
        for (auto attr : m_attributes) {
            if (attr->m_binded) continue; //already attached

            if (attr->m_value == n) // m_value contient le nom
                return attr;
        }
        return nullptr;
    }

    const NodeTreeElement * findFirstChild(const std::string & value) const {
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

    NodeTreeElement * addChild(const std::string & name) override {
        NodeTreeElement * child = new NodeTreeElement(name,this,m_root);
        m_childs_elements.push_back(child);
        m_all_childs.push_back(child);

        return child;
    }

    NewLineTreeElement * addNewLine() override {
        NewLineTreeElement * elmt = new NewLineTreeElement(this,m_root);
        m_all_childs.push_back(elmt);
        return elmt;
    }

    CommentTreeElement * addComment(const std::string & str) override {
        CommentTreeElement * elmt = new CommentTreeElement(str,this, m_root);
        m_all_childs.push_back(elmt);
        return elmt;
    }

    AttributeElement * addAttribute(const std::string & name, const std::string & value) override {
        if (auto attr = Attribute(name)) {
            std::cerr << "[XML] Warning : attribute " << name << " is already set in " << Value() << std::endl;
            attr->m_attribute = value;
            return attr;
        } else {
            auto nattr = new AttributeElement(name, value, this, m_root);
            m_attributes.push_back(nattr);
            return nattr;
        }
    }

    Range<TreeElement> all_childs(bool includeBinded = false) override { return Range<TreeElement>(m_all_childs, includeBinded); }

    Range<AttributeElement> attributes(bool includeBinded = false) override { return Range<AttributeElement>(m_attributes, includeBinded); }

    Range<NodeTreeElement> childs(bool includeBinded = false) override { return Range<NodeTreeElement>(m_childs_elements, includeBinded); }

protected:
    std::vector<AttributeElement*> m_attributes;
    std::vector<TreeElement*> m_all_childs;
    std::vector<NodeTreeElement*> m_childs_elements;

    NodeTreeElement(const std::string & v, TreeElement * p, RootTreeElement * r)
    : TreeElement(v,p,r)
    {}

};


class RootTreeElement : public NodeTreeElement, public core::InternalData {
    friend class TreeElement;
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

    void store_in_root(TreeElement * e) {
        e->m_root = this;
        if (e != this)
            m_sptr.push_back(std::shared_ptr<TreeElement>(e));
    }

private:
    RootTreeElement(const std::string & s)
    : NodeTreeElement(s,NULL,this) {}

    std::vector<BaseConnectionLoading::SPtr> m_connections;
    std::vector<std::shared_ptr<TreeElement> > m_sptr; // keep all elements in memory until root is alive (always except in reload)
};

inline void TreeElement::store_in_root(RootTreeElement * root) {
    root->store_in_root(this);
}


}
