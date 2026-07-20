#pragma once

#include <assist/core/model/InternalData.h>

namespace assist::treeio {

class SaveStatus : public core::InternalData {
public:

    typedef std::shared_ptr<SaveStatus> SPtr;

    typedef enum {
        MODE_NORMAL,
        MODE_FORCE_NOSAVE,
        MODE_FORCE_SAVE,
        MODE_LOADED,
    } Save_Mode;

    SaveStatus(Save_Mode m = MODE_FORCE_NOSAVE)
    : m_loaded_raw(false)
    , m_mode(m)
    {}

    SaveStatus(const std::string & l,Save_Mode m = MODE_LOADED)
    : m_loaded_raw(true)
    , m_mode(m)
    , m_loaded(l)
    {}

    void change_mode() {
        if (m_loaded_raw) {
            if (getMode() == SaveStatus::MODE_NORMAL) m_mode = MODE_FORCE_SAVE;
            else if (getMode() == SaveStatus::MODE_FORCE_SAVE) m_mode = MODE_FORCE_NOSAVE;
            else if (getMode() == SaveStatus::MODE_FORCE_NOSAVE) m_mode = MODE_LOADED;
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
        } else if (m_mode == MODE_LOADED) {
            os << m_loaded;
            return true;
        }

        return false;
    }

    Save_Mode getMode() { return m_mode; }

    void setMode(Save_Mode m) { m_mode = m; }

    const std::string & getLoadedStringValue() { return m_loaded; }

private:
    bool m_loaded_raw;
    Save_Mode m_mode;
    std::string m_loaded;
};

}
