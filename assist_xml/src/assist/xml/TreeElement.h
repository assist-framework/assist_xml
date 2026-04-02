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
#include <assist/core/helper/BackTrace.h>

namespace assist::core {

class BaseConnectable;

}

namespace assist::xml {

class RootTreeElement;
class TreeElement;
class AttributeElement;
class NewLineTreeElement;
class CommentTreeElement;

//template <typename T>
//struct Range {
//    struct iterator {
//        T* const* ptr = nullptr;     // pointeur courant dans le vecteur
//        T* const* end_ptr = nullptr; // fin
//        bool includeBinded = false;  // doit-on inclure les éléments bindés ?

//        iterator(T* const* p = nullptr, T* const* e = nullptr, bool include = false)
//            : ptr(p), end_ptr(e), includeBinded(include)
//        {
//            skipBinded();
//        }

//        void skipBinded() {
//            while(ptr != end_ptr && !includeBinded && (*ptr)->getBind() != NULL) {
//                ++ptr;
//            }
//        }

//        bool operator!=(const iterator& other) const { return ptr != other.ptr; }

//        iterator& operator++() {
//            ++ptr;
//            skipBinded();
//            return *this;
//        }

//        T* operator*() const { return *ptr; }
//    };

//    T* const* begin_ptr = nullptr;
//    T* const* end_ptr = nullptr;

//    bool includeBinded = false;

//    Range() = default;

//    Range(std::vector<T*>& vec, bool include = false)
//        : begin_ptr(vec.empty() ? nullptr : vec.data()),
//          end_ptr(vec.empty() ? nullptr : vec.data() + vec.size()),
//          includeBinded(include)
//    {}

//    iterator begin() const { return iterator(begin_ptr, end_ptr, includeBinded); }
//    iterator end() const { return iterator(end_ptr, end_ptr, includeBinded); }

//    size_t size() const {
//       size_t count = 0;
//       for (auto it = begin(); it != end(); ++it) ++count;
//       return count;
//    }

//    T* operator[](size_t index) const {
//       size_t i = 0;
//       for (auto it = begin(); it != end(); ++it) {
//           if (i == index) return *it;
//           ++i;
//       }
//       return nullptr; // out-of-range → retourne nullptr
//    }
//};



class BaseTreeElement {
    friend class TreeElement;
    friend class RootTreeElement;

public:
    virtual ~BaseTreeElement() {}

    void bind(void * b);

    const std::string & Value() const { return m_value; }

    void * getBind() { return m_binded; }

    TreeElement * getParent() { return m_parent; }

protected:
    std::string m_value;
    RootTreeElement * m_root;
    TreeElement * m_parent;
    void * m_binded;

    inline void store_in_root(RootTreeElement * root);

    inline void delete_in_root(RootTreeElement * root,BaseTreeElement * elmt);

    BaseTreeElement(const std::string & v, TreeElement * p, RootTreeElement * r)
    : m_value(v)
    , m_root(r)
    , m_parent(p)
    , m_binded(NULL)
    {
        store_in_root(m_root);
    }
};

class AttributeElement : public BaseTreeElement {
    friend class TreeElement;
    friend class NodeTreeElement;
private:
    AttributeElement(const std::string& txt,const std::string & a, TreeElement * p, RootTreeElement * r)
    : BaseTreeElement(txt,p,r)
    , m_attribute(a){}

protected:
    std::string m_attribute;

public:
    void set(const std::string & attr) { m_attribute = attr; }

    const std::string& get() const { return m_attribute; }

};

class BaseTextElement : public BaseTreeElement {
protected:
    BaseTextElement(const std::string & s, TreeElement * p, RootTreeElement * r)
    : BaseTreeElement(s,p,r) {
        m_binded = this;
    }
};

class CommentTreeElement : public BaseTextElement {
    friend class TreeElement;
private:
    CommentTreeElement(const std::string & s, TreeElement * p, RootTreeElement * r)
    : BaseTextElement(s,p,r) {}
};

class NewLineTreeElement : public BaseTextElement {
    friend class TreeElement;
private:
    NewLineTreeElement(TreeElement * p, RootTreeElement * r)
    : BaseTextElement("\n",p,r) {}
};


class TreeElement : public BaseTreeElement {
    friend class RootTreeElement;
    friend class NodeTreeElement;
public:

    virtual ~TreeElement() {}

    AttributeElement* Attribute(const std::string & n) const {
        for (auto attr : m_attributes) {
            // if (! includeBinded) {
            //     if (attr->m_binded) continue; //already attached
            // }

            if (attr->m_value == n) // m_value contient le nom
                return attr;
        }
        return nullptr;
    }

    RootTreeElement * getRoot() { return m_root; }

    inline AttributeElement * addAttribute(const std::string & key, const std::string & val) {
        auto attr = createAttribute(key);
        attr->set(val);
        return attr;
    }

    void delAttribute(AttributeElement* attr) {
        if (!attr) return;

        auto it = std::find_if(m_attributes.begin(), m_attributes.end(),
             [attr](AttributeElement * a) { return a == attr; });

        if (it != m_attributes.end()) {
            m_attributes.erase(it);
            delete *it;
        }
    }

    void delAttribute(const std::string& key) {
        delAttribute(Attribute(key));
    }

    TreeElement * addChild(const std::string & name) {
        TreeElement * child = new TreeElement(name,this,m_root);
        m_childs.push_back(child);
        m_all_childs.push_back(child);
        return child;
    }

    NewLineTreeElement * addNewLine() {
        NewLineTreeElement * elmt = new NewLineTreeElement(this,m_root);
        m_all_childs.push_back(elmt);
        return elmt;
    }

    CommentTreeElement * addComment(const std::string & str) {
        CommentTreeElement * elmt = new CommentTreeElement(str,this, m_root);
        m_all_childs.push_back(elmt);
        return elmt;
    }

    Iterable<AttributeElement> attributes(bool includeBinded = false) {
        return core::makeFilterIterable<AttributeElement>(m_attributes, [includeBinded](AttributeElement * attr) -> AttributeElement *{
            if (includeBinded) return attr;
            if (! attr->getBind()) return attr;
            return NULL;
        });
    }

    Iterable<TreeElement> childs(bool includeBinded = false) {
        return core::makeFilterIterable<TreeElement>(m_childs, [includeBinded](TreeElement * c) -> TreeElement *{
            if (includeBinded) return c;
            if (! c->getBind()) return c;
            return NULL;
        });
    }

    Iterable<BaseTreeElement> all_childs(bool includeBinded = false) {
        return core::makeFilterIterable<BaseTreeElement>(m_all_childs, [includeBinded](BaseTreeElement * c) -> BaseTreeElement *{
            if (includeBinded) return c;
            if (! c->getBind()) return c;
            return NULL;
        });

    }

    TreeElement * getParent() { return m_parent; }

    bool hasChilds() { return m_childs.size(); }

    template<class T>
    inline AttributeElement * writeAttribute(const std::string & key,const T & v) {
        std::ostringstream ss;
        ss << v;
        return addAttribute(key,ss.str());
    }

    template<class T>
    inline void readAttribute(const std::string & key,T & v) {
        auto attr = Attribute(key);
        if (!attr) return;

        std::string line = attr->get();
        std::stringstream ss(line);
        ss >> v;
    }

    void delChild(TreeElement* c) {
        c->detach();
        delete_in_root(getRoot(),c);
    }

    // ------------------------
    // insertAfter : déplace un node existant après "after"
    // ------------------------
    TreeElement* insertAfter(TreeElement* nodeToMove, BaseTreeElement* after) {
        if (!nodeToMove) return nullptr;

        // 1️⃣ retirer nodeToMove de m_childs et m_all_childs
        auto itChild = std::find(m_childs.begin(), m_childs.end(), nodeToMove);
        if (itChild != m_childs.end()) m_childs.erase(itChild);

        auto itAll = std::find(m_all_childs.begin(), m_all_childs.end(), nodeToMove);
        if (itAll != m_all_childs.end()) m_all_childs.erase(itAll);

        // 2️⃣ trouver la position dans m_all_childs pour insertion
        auto insertIt = m_all_childs.end(); // par défaut fin
        if (after) {
            auto it = std::find(m_all_childs.begin(), m_all_childs.end(), after);
            if (it != m_all_childs.end()) {
                insertIt = it + 1;
            }
        }

        m_all_childs.insert(insertIt, nodeToMove);

        // pour m_childs : on insère si c'est un TreeElement (pas commentaire/newline)
        if (std::find(m_childs.begin(), m_childs.end(), nodeToMove) == m_childs.end())
        {
            auto it = m_childs.end();
            if (after) {
                auto itC = std::find(m_childs.begin(), m_childs.end(), after);
                if (itC != m_childs.end()) it = itC + 1;
            }
            m_childs.insert(it, nodeToMove);
        }

        return nodeToMove;
    }

    // ------------------------
    // addCommentAfter : ajoute un commentaire après "after"
    // ------------------------
    CommentTreeElement* addCommentAfter(const std::string& commentText, BaseTreeElement* after) {
        CommentTreeElement* comment = new CommentTreeElement(commentText, this, m_root);

        auto insertIt = m_all_childs.end();
        if (after) {
            auto it = std::find(m_all_childs.begin(), m_all_childs.end(), after);
            if (it != m_all_childs.end()) insertIt = it + 1;
        }

        m_all_childs.insert(insertIt, comment);

        return comment;
    }

    // ------------------------
    // addTextAfter : ajoute un texte simple après "after" (si besoin)
    // ------------------------
    NewLineTreeElement* addTextAfter(BaseTreeElement* after) {
        NewLineTreeElement* txt = new NewLineTreeElement(this, m_root);

        auto insertIt = m_all_childs.end();
        if (after) {
            auto it = std::find(m_all_childs.begin(), m_all_childs.end(), after);
            if (it != m_all_childs.end()) insertIt = it + 1;
        }

        m_all_childs.insert(insertIt, txt);
        return txt;
    }


    void detach() {
        {
            auto it = std::find(m_parent->m_childs.begin(), m_parent->m_childs.end(), this);
            if (it != m_parent->m_childs.end()) {
                m_parent->m_childs.erase(it);
                return;
            }
        }

        {
            auto it = std::find(m_parent->m_all_childs.begin(), m_parent->m_all_childs.end(), this);
            if (it != m_parent->m_all_childs.end()) {
                m_parent->m_all_childs.erase(it);
            }
        }

        m_parent = NULL;
    }

protected:
    std::vector<AttributeElement* > m_attributes;
    std::vector<TreeElement*> m_childs;
    std::vector<BaseTreeElement*> m_all_childs;

    TreeElement(const std::string & v, TreeElement * p, RootTreeElement * r)
    : BaseTreeElement(v,p,r)
    {}

    AttributeElement * createAttribute(const std::string & name) {
        if (auto attr = Attribute(name)) {
            std::cerr << "[XML] Warning : attribute " << name << " is already set in " << Value() << std::endl;
            core::helper::BackTrace::dump(5);
            return attr;
        } else {
            auto nattr = new AttributeElement(name, "", this, m_root);
            m_attributes.push_back(nattr);
            return nattr;
        }
    }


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

    static inline std::string exportStr() { return "#"; }

    static void appendPathToInput(std::string & link, core::ContainerContext *ctx, core::BaseConnectable * c);

    static void appendPathToOutput(std::string & link, core::ContainerContext *ctx, core::BaseConnectable * c);

    std::string getError() { return error.str(); }

protected:
   virtual bool load() = 0;

   bool m_loaded;
   std::stringstream error;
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
        if (e != this)
            m_sptr.push_back(std::shared_ptr<BaseTreeElement>(e));
    }

    void del_in_root(BaseTreeElement* e) {
        auto it = std::find_if(m_sptr.begin(),m_sptr.end(),
            [e](const std::shared_ptr<BaseTreeElement>& ptr) {
                return ptr.get() == e;
            });

        if (it != m_sptr.end()) {
            m_sptr.erase(it);  // décrémente le refcount
        }
    }

private:
    RootTreeElement(const std::string & s)
    : TreeElement(s,NULL,this) {}

    std::vector<BaseConnectionLoading::SPtr> m_connections;
    std::vector<std::shared_ptr<BaseTreeElement> > m_sptr; // keep all elements in memory until root is alive (always except in reload)
};

inline void BaseTreeElement::store_in_root(RootTreeElement * root) {
    root->store_in_root(this);
}

inline void BaseTreeElement::delete_in_root(RootTreeElement * root,BaseTreeElement * elmt) {
    root->del_in_root(elmt);
}

inline void BaseTreeElement::bind(void * b) {
    if (m_binded != NULL) {
        if (m_binded == b) return;

        // std::cerr << "[XML] Warning : " << Value() << " is already binded in " << getParent()->Value() << std::endl;
        // core::helper::BackTrace::dump();
    }

    m_binded = b;
}
}
