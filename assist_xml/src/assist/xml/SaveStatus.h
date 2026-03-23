#pragma once

#include <assist/core/model/InternalData.h>

namespace assist::xml {



class SaveStatus : public core::InternalData {
public:

    typedef std::shared_ptr<SaveStatus> SPtr;

    typedef enum {
        MODE_NORMAL,
        MODE_FORCE_NOSAVE,
        MODE_FORCE_SAVE,
        MODE_XML_LOADED,
    } Save_Mode;

    SaveStatus(const std::string & l,Save_Mode m = MODE_XML_LOADED)
    : m_loaded_from_xml(true)
    , m_mode(MODE_NORMAL)
    , m_loaded(l)
    {}

//    void set_xml() {
//        m_loaded = l;
//        m_loaded_from_xml = true;
//        m_mode = m;
//    }

    void change_mode() {
        if (m_loaded_from_xml) {
            if (getMode() == SaveStatus::MODE_NORMAL) m_mode = MODE_FORCE_SAVE;
            else if (getMode() == SaveStatus::MODE_FORCE_SAVE) m_mode = MODE_FORCE_NOSAVE;
            else if (getMode() == SaveStatus::MODE_FORCE_NOSAVE) m_mode = MODE_XML_LOADED;
            else m_mode = MODE_NORMAL;
        } else {
            if (getMode() == SaveStatus::MODE_NORMAL) m_mode = MODE_FORCE_SAVE;
            else if (getMode() == SaveStatus::MODE_FORCE_SAVE) m_mode = MODE_FORCE_NOSAVE;
            else m_mode = MODE_NORMAL;
        }
    }

    bool save(core::BaseData * c, std::ostream & os) {
        if (m_mode == MODE_FORCE_NOSAVE) return false;

        if (m_mode == MODE_FORCE_SAVE) {
            os << c->getValueString();
            return true;
        } else if (m_mode == MODE_NORMAL) {
            if (c->getNbModification() == 0) return false;
            std::string value = c->getValueString();
            if (value == c->getDefaultValueString()) return false;

            os << c->getValueString();
            return true;
        } else if (m_mode == MODE_XML_LOADED) {
            os << m_loaded;
            return true;
        }

        return false;
    }

    Save_Mode getMode() { return m_mode; }

    void setMode(Save_Mode m) { m_mode = m; }

    const std::string & getLoadedStringValue() { return m_loaded; }

//    void setLoaded(const std::string & s) { m_loaded = s; }

private:
    std::string m_loaded;
    Save_Mode m_mode;
    bool m_loaded_from_xml;
};

// /// Small Internal to change saving status of data
// class SaveStatus : public core::InternalData {
// public:

//     typedef enum {
//         MODE_NORMAL,
//         MODE_FORCE_NOSAVE,
//         MODE_FORCE_SAVE,
//         MODE_SAVE_LOADED,
//     } Save_Mode;

//     typedef std::shared_ptr<SaveStatus> SPtr;

//     virtual bool save(core::BaseData * , std::ostream & ) = 0;

//     virtual void change_mode() = 0;

//     Save_Mode getMode() { return m_mode; }

// protected:
//     Save_Mode m_mode;
// };


// class DefaultSaveStatus : public SaveStatus {
// public:

//     typedef std::shared_ptr<DefaultSaveStatus> SPtr;

//     void change_mode() override {
//         if (getMode() == SaveStatus::MODE_NORMAL) m_mode = MODE_FORCE_SAVE;
//         else if (getMode() == SaveStatus::MODE_FORCE_SAVE) m_mode = MODE_FORCE_NOSAVE;
//         else m_mode = MODE_NORMAL;
//     }

//     bool save(core::BaseData * c, std::ostream & os) override {
//         if (m_mode == MODE_FORCE_NOSAVE) return false;

//         if (m_mode == MODE_FORCE_SAVE) {
//             os << c->getValueString();
//             return true;
//         } else if (m_mode == MODE_NORMAL) {
//             if (c->getNbModification() == 0) return false;
//             std::string value = c->getValueString();
//             if (value == c->getDefaultValueString()) return false;

//             os << c->getValueString();
//             return true;
//         }

//         return false;
//     }
// };

// class SaveStatusLoaded : public SaveStatus {
// public:

//     typedef std::shared_ptr<SaveStatusLoaded> SPtr;

//     SaveStatusLoaded(const std::string & l)
//     : m_loaded(l) {
//         m_mode = MODE_SAVE_LOADED;
//     }

//     void change_mode() override {
//         if (getMode() == SaveStatus::MODE_NORMAL) m_mode = MODE_FORCE_SAVE;
//         else if (getMode() == SaveStatus::MODE_FORCE_SAVE) m_mode = MODE_FORCE_NOSAVE;
//         else if (getMode() == SaveStatus::MODE_FORCE_NOSAVE) m_mode = MODE_SAVE_LOADED;
//         else m_mode = MODE_NORMAL;
//     }

//     bool save(core::BaseData * c, std::ostream & os) override {
//         if (m_mode == MODE_FORCE_NOSAVE) return false;

//         if (m_mode == MODE_FORCE_SAVE) {
//             os << c->getValueString();
//             return true;
//         } else if (m_mode == MODE_NORMAL) {
//             if (c->getNbModification() == 0) return false;
//             std::string value = c->getValueString();
//             if (value == c->getDefaultValueString()) return false;

//             os << c->getValueString();
//             return true;
//         } else if (m_mode == MODE_SAVE_LOADED) {
//             os << m_loaded;
//             return true;
//         }

//         return false;
//     }

// private:
//     std::string m_loaded;
// };

}
