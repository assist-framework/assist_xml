#pragma once

#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <ostream>
#include <sstream>
#include <assist/core/model/InternalData.h>
#include <assist/core/model/Base.h>
#include <assist/core/helper/BackTrace.h>

namespace assist::ast {

class AstElement {
public:
    virtual ~AstElement() {}

    const std::type_info & getTypeInfo() const { return typeid(*this); }

    template<class T>
    inline void bind(T * b) {
        if (m_binded != NULL) {
            if (m_binded == b) return;

            // std::cerr << "[TreeIO] Warning : " << Value() << " is already binded in " << getParent()->Value() << std::endl;
            // core::helper::BackTrace::dump();
        }

        m_binded = b;
        m_bind_type = &typeid(T);
    }

    void * getBind() { return m_binded; }

    template<class T>
    bool is() const { return dynamic_cast<const T*>(this) != nullptr; }

    template<class T>
    T * as() { return dynamic_cast<T*>(this); }

    template<class T>
    const T * as() const {
        T * res = dynamic_cast<const T*>(this);
        if (! res) std::cerr << "[AST] provided element is not a " << typeid(T) << ". Provided type is " << getTypeInfo() << std::endl;
        return res;
    }

protected:
    void * m_binded;
    const std::type_info * m_bind_type;
};

using AstElementPtr = std::shared_ptr<AstElement>;

class RootAstElement : public AstElement {
public:

    typedef std::shared_ptr<RootAstElement> SPtr;

    static SPtr create() { return SPtr(new RootAstElement()); }

};

class AstAttribute : public AstElement {
public:

    AstAttribute()
    {}

    typedef std::shared_ptr<AstAttribute> SPtr;

    static SPtr create() { return SPtr(new AstAttribute()); }

    const std::string & getValue() { return m_value; }

    void setValue(const std::string & str) { m_value = str; }

    bool isConnected() { return m_connected_path.empty(); }

    void addConnectionPath(const std::string & path) { m_connected_path.insert(path); }

    void setInProxyExport(const std::string & p) { m_proxy_in_name = p; }

    void setOutProxyExport(const std::string & p) { m_proxy_out_name = p; }

    bool isInProxyExported() { return m_proxy_in_name.size(); }

    bool isOutProxyExported() { return m_proxy_out_name.size(); }

    const std::string & getInProxyExport() { return m_proxy_in_name; }

    const std::string & getOutProxyExport() { return m_proxy_out_name; }

    void addInMultiplexExport(const std::string & m) { m_multiplex_in.insert(m); }

    void addOutMultiplexExport(const std::string & m) { m_multiplex_out.insert(m); }

    const std::unordered_set<std::string> & getInMultiplexExport() { return m_multiplex_in; }

    const std::unordered_set<std::string> & getOutMultiplexExport() { return m_multiplex_out; }

private:
    std::string m_value;
    std::unordered_set<std::string> m_connected_path;
    std::string m_proxy_in_name;
    std::string m_proxy_out_name;
    std::unordered_set<std::string> m_multiplex_in;
    std::unordered_set<std::string> m_multiplex_out;
};

class AstParamContainer : public AstElement {
public:

    typedef std::shared_ptr<AstParamContainer> SPtr;

    AstAttribute::SPtr addAttribute(const std::string & name,AstAttribute::SPtr attr) {
        if (attr)
            m_attributes[name] = attr;
        return attr;
    }

    AstAttribute::SPtr getAttribute(const std::string & name) {
        auto it = m_attributes.find(name);
        if (it == m_attributes.cend()) return NULL;
        return it->second;
    }

    virtual std::string getName() = 0;

    const std::unordered_map<std::string,AstAttribute::SPtr> & getAttributes() { return m_attributes; }

private:
    std::unordered_map<std::string,AstAttribute::SPtr> m_attributes;
};

}
