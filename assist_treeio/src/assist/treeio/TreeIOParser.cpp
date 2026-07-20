#include <assist/core/model/Context.h>
#include <assist/treeio/TreeIOParser.h>
#include <filesystem>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/PluginRepository.h>

namespace assist::treeio {

static std::function<void(const std::string &)> s_load = [](const std::string &) { std::cerr << "[TreeIOParserSPtr] Non load function propvided" << std::endl; };
static std::function<void(const std::string &)> s_save = [](const std::string &) { std::cerr << "[TreeIOParserSPtr] Non savefunction propvided" << std::endl; };

using ParserFactory = std::function<TreeIOParserSPtr()>;
static std::unordered_map<std::string, ParserFactory> s_parsersByName;
static std::unordered_map<std::string, ParserFactory> s_parsersByExt;

TreeIOParserSPtr TreeIOParserRegistry::getParserByName(const std::string & name) {
    auto it = s_parsersByName.find(name);
    if (it == s_parsersByName.end()) return nullptr;
    return it->second();
}

TreeIOParserSPtr TreeIOParserRegistry::getParserByExt(const std::string & ext) {
    if (ext == "flow") core::helper::PluginRepository::load_plugin("assist_xml");
    else if (ext == "view") core::helper::PluginRepository::load_plugin("assist_xml");
    else if (ext == "xml") core::helper::PluginRepository::load_plugin("assist_xml");
    else if (ext == "ts") core::helper::PluginRepository::load_plugin("assist_dsl");

    auto it = s_parsersByExt.find(ext);
    if (it == s_parsersByExt.end()) return nullptr;
    return it->second();
}


TreeIOParserSPtr TreeIOParserRegistry::getParserByFilename(const std::string &l) {
    std::filesystem::path file(l);
    std::string ext = file.extension();
    ext = ext.substr(1);
    return getParserByExt(ext);
}

void TreeIOParserRegistry::internal_register(const char * name,const char * ext,std::function<TreeIOParserSPtr()>f) {
    // Enregistrement par nom
    s_parsersByName[name] = f;

    // Découpage des extensions
    std::string extensions(ext);
    std::stringstream ss(extensions);
    std::string token;

    while (std::getline(ss, token, ';')) {
        if (!token.empty()) {
            s_parsersByExt[token] = f;
        }
    }
}

static void indent(std::ostream& out, int depth) {
    for (int i = 0; i < depth; ++i)
        out << "    "; // 4 spaces
}

static bool sameIdentity(treeio::TreeElement* a, treeio::TreeElement* b) {
    return a->Value() == b->Value() && a->getBind() == b->getBind();
}

static void serializeNode(treeio::TreeElement* node,
                          std::ostream& out,
                          int depth)
{
    indent(out, depth);
    out << "<" << node->Value();

    // ---- attributes ----
    for (auto attr : node->attributes(true))
    {
        out << " " << attr->Value()
            << "=\"" << attr->get() << "\"";
    }

    // ---- no children ----
    if (!node->hasChilds())
    {
        out << " />";
        return;
    }

    out << ">\n";

    // ---- children (ORDER IS CRITICAL) ----
    for (auto child : node->all_childs(true))
    {
        if (auto n = dynamic_cast<treeio::TreeElement*>(child))
        {
            serializeNode(n, out, depth + 1);
            out << "\n";
        }
        else if (auto comment = dynamic_cast<treeio::CommentTreeElement*>(child))
        {
            indent(out, depth + 1);
            out << "<!-- " << comment->Value() << " -->\n";
        }
        else if (dynamic_cast<treeio::NewLineTreeElement*>(child))
        {
            out << "\n"; // preserve blank line
        }
    }

    indent(out, depth);
    out << "</" << node->Value() << ">";
}

static std::string serializeNodeToString(treeio::TreeElement* node)
{
    std::ostringstream out;
    serializeNode(node, out, 0);
    return out.str();
}

static treeio::TreeElement* findEquivalentChild(treeio::TreeElement* parentSaved,treeio::TreeElement* childLoaded) {
    for (auto child : parentSaved->childs(true))
    {
        if (sameIdentity(child, childLoaded))
            return child;
    }
    return nullptr;
}

static void mergeAttributs(treeio::TreeElement* loaded,treeio::TreeElement* saved) {
    for (auto attrLoaded : loaded->attributes(true)) {
        if (attrLoaded->getBind()) continue; //do not resave attributes that was binded (may have been deleted)
        if (saved->Attribute(attrLoaded->Value())) continue;

        saved->addAttribute(attrLoaded->Value(),attrLoaded->get())->bind(attrLoaded->getBind());
    }
}

static void mergeNode(treeio::TreeElement* loaded,treeio::TreeElement* saved) {
    if (!loaded || !saved) return;

    // merge attributs
    mergeAttributs(loaded, saved);

    treeio::BaseTreeElement* lastInsertedInSaved = nullptr;

    for (auto childLoadedBase : loaded->all_childs(true)) {
        // ----------------------------
        // CAS 1 : Commentaire
        // ----------------------------
        if (auto comment = dynamic_cast<treeio::CommentTreeElement*>(childLoadedBase)) {
            auto inserted = saved->addCommentAfter(comment->Value(), lastInsertedInSaved);
            lastInsertedInSaved = inserted;
            continue;
        }

        // ----------------------------
        // CAS 2 : NewLine
        // ----------------------------
        if (dynamic_cast<treeio::NewLineTreeElement*>(childLoadedBase)) {
            auto inserted = saved->addTextAfter(lastInsertedInSaved);
            lastInsertedInSaved = inserted;
            continue;
        }

        // ----------------------------
        // CAS 3 : TreeElement
        // ----------------------------
        auto childLoaded = dynamic_cast<treeio::TreeElement*>(childLoadedBase);

        if (!childLoaded) continue;

        treeio::TreeElement* equivalent = findEquivalentChild(saved, childLoaded);

        if (equivalent) {
            // existe → merge récursif
            mergeNode(childLoaded, equivalent);
            lastInsertedInSaved = equivalent;
        } else {
            // // n'existe plus → on l’ajoute en commentaire
            // std::string serialized = serializeNodeToString(childLoaded);
            // auto inserted = saved->addCommentAfter(serialized, lastInsertedInSaved);
            // lastInsertedInSaved = inserted;

            std::string serialized = serializeNodeToString(childLoaded);

            std::istringstream stream(serialized);
            std::string line;

            while (std::getline(stream, line))
            {
                std::string trimmed = line;
                trimmed.erase(0, trimmed.find_first_not_of(" \t"));

                treeio::BaseTreeElement* inserted = nullptr;

                if (trimmed.rfind("<!--", 0) == 0)
                {
                    // Extraire le contenu du commentaire
                    size_t start = trimmed.find("<!--") + 4;
                    size_t end = trimmed.rfind("-->");

                    std::string content;

                    if (end != std::string::npos && end > start)
                        content = trimmed.substr(start, end - start);
                    else
                        content = trimmed;

                    // garder la trace que c'était déjà un commentaire
                    inserted = saved->addCommentAfter("[original-comment] " + content,
                                                      lastInsertedInSaved);
                }
                else
                {
                    inserted = saved->addCommentAfter(line, lastInsertedInSaved);
                }

                lastInsertedInSaved = inserted;
            }
        }
    }
}

treeio::RootTreeElement::SPtr TreeIOParserRegistry::make_incremental(const RootTreeElement::SPtr loaded,RootTreeElement::SPtr saved) {
    mergeNode(loaded.get(), saved.get());
    return saved;
}

void TreeIOParserRegistry::save(const std::string & fn) { s_save(fn); }

void TreeIOParserRegistry::load(const std::string & fn) { s_load(fn); }

void TreeIOParserRegistry::setSave(std::function<void(const std::string&)> fn) { s_save = fn; }

void TreeIOParserRegistry::setLoad(std::function<void(const std::string&)> fn) { s_load = fn; }

}
