#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlLoader.h>
#include <fstream>
#include <sstream>

#define VERSION "2.0"

namespace assist::xml {


static void recursive_load_from_xml(TreeElement* element, TiXmlNode* xmlNode)
{

    // Parcours de TOUS les enfants (ordre exact conservé)
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling())
    {
        switch (child->Type())
        {
        case TiXmlNode::TINYXML_ELEMENT:
        {
            TiXmlElement* e = child->ToElement();
            TreeElement* te = element->addChild(e->Value());

            for (const TiXmlAttribute* attr = e->FirstAttribute(); attr; attr = attr->Next())
                te->addAttribute(attr->Name(), attr->ValueStr());

            recursive_load_from_xml(te, child);
            break;
        }

        case TiXmlNode::TINYXML_COMMENT:
        {
            // Commentaire XML
            const char* txt = child->Value();
            element->addComment(txt ? txt : "");
            break;
        }

        default:
            element->addNewLine();
            break;
        }
    }
}

// const char * XmlLoader::version(const std::string filename) {
//     TiXmlDocument doc;
//     if (!doc.LoadFile(filename)) {
//         return NULL;
//     }
//     return doc.ToDeclaration()->Version();
// }

std::string XmlLoader::version(const std::string &filename)
{
    TiXmlDocument doc;
    if (!doc.LoadFile(filename))
        return {};

    // find the declaration node anywhere at top level
    TiXmlNode *node = doc.FirstChild();
    while (node && node->Type() != TiXmlNode::TINYXML_DECLARATION)
        node = node->NextSibling();

    auto decl = node ? node->ToDeclaration() : nullptr;
    if (!decl)
        return {};

    // copy before doc goes out of scope
    return std::string(decl->Version());
}

static std::string preprocess_file(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in)
        return {};

    std::ostringstream out;
    std::string line;

    bool insideText = false;

    while (std::getline(in, line))
    {
        std::string trimmed = line;
        trimmed.erase(0, trimmed.find_first_not_of(" \t"));

        // Détection simple
        if (trimmed.find('<') != std::string::npos &&
            trimmed.find('>') != std::string::npos)
        {
            // ligne avec balise → probablement structure
            insideText = false;
        }
        else if (!trimmed.empty())
        {
            // texte brut
            insideText = true;
        }

        bool isEmpty = std::all_of(line.begin(), line.end(), [](unsigned char c) {
            return std::isspace(c);
        });

        if (isEmpty && !insideText)
        {
            out << "<?EMPTY_LINE?/>\n";
        }
        else
        {
            out << line << "\n";
        }
    }

    return out.str();
}

RootTreeElement::SPtr XmlLoader::do_load_document(const std::string& filename)
{
    std::string xml = preprocess_file(filename);
    if (xml.empty())
        return nullptr;

    TiXmlDocument doc;
    doc.Parse(xml.c_str());
    if (doc.Error())
    {
        std::cerr << "TinyXML error: " << doc.ErrorDesc() << std::endl;
        return nullptr;
    }

    TiXmlElement* rootElement = doc.RootElement();
    if (!rootElement)
        return nullptr;

    auto root = RootTreeElement::create(rootElement->Value());

    for (const TiXmlAttribute* attr = rootElement->FirstAttribute(); attr; attr = attr->Next())
        root->addAttribute(attr->Name(), attr->ValueStr());

    recursive_load_from_xml(root.get(), rootElement);
    return root;
}


// static void recursive_save_to_xml(TreeElement * root, TiXmlElement *rootXml) {
//     for (auto attr : root->attributes(true)) {
//         rootXml->SetAttribute(attr->Value().c_str(), attr->get().c_str());
//     }

//     for (auto child : root->all_childs(true)) {
//         if (auto c = dynamic_cast<TreeElement*>(child)) {
//             TiXmlElement t(child->Value());
//             recursive_save_to_xml(c, &t);
//             rootXml->InsertEndChild(t);
//         } else if (dynamic_cast<CommentTreeElement*>(child)) {
//             TiXmlComment t(child->Value().c_str());
//             rootXml->InsertEndChild(t);
//         } else if (dynamic_cast<NewLineTreeElement*>(child)) {
//             TiXmlText t("\n");
//             t.SetCDATA(false);
//             rootXml->InsertEndChild(t);
//         } else {
//             std::cerr << "Element type non  handeled " << core::helper::NameDecoder::decodeFullName(typeid(*root)) << std::endl;
//         }
//     }
// }

// bool XmlLoader::do_save_document(RootTreeElement::SPtr root, const std::string&  filename)
// {
//     TiXmlDocument xmlDoc;

//     TiXmlDeclaration decl(VERSION, "", "");
//     xmlDoc.InsertEndChild(decl);

//     // for (auto attr : root->attributes(true)) {
//     //     node.SetAttribute(attr->Value().c_str(), attr->get().c_str());
//     // }

//     TiXmlElement node(root->Value().c_str());
//     recursive_save_to_xml(root.get(), &node);
//     xmlDoc.InsertEndChild(node);

//     // // ignore first level
//     // for (auto it = root->childs().cbegin(); it != root->childs().cend(); it++)
//     // {
//     //     TiXmlElement node((*it)->Value());
//     //     recursive_save_to_xml((*it), &node);
//     //     xmlDoc.InsertEndChild(node);
//     // }

//     return xmlDoc.SaveFile(filename);
// }
static void write_indent(std::ostream& os, int indent)
{
    for (int i = 0; i < indent; ++i)
        os << "    "; // 4 espaces
}

static void write_element(std::ostream& os, TreeElement* root, int indent = 0)
{
    write_indent(os, indent);
    os << "<" << root->Value();

    // attributs
    for (auto attr : root->attributes(true))
    {
        os << " " << attr->Value()
           << "=\"" << attr->get() << "\"";
    }

    auto children = root->all_childs(true);

    if (children.empty()) {
        os << "/>\n";
        return;
    }

    os << ">\n";

    for (auto child : children)
    {
        if (auto c = dynamic_cast<TreeElement*>(child))
        {
            write_element(os, c, indent + 1);
        }
        else if (auto comment = dynamic_cast<CommentTreeElement*>(child))
        {
            write_indent(os, indent + 1);
            os << "<!-- " << comment->Value() << " -->\n";
        }
        else if (dynamic_cast<NewLineTreeElement*>(child))
        {
            os << "\n"; // vraie ligne vide
        }
    }

    write_indent(os, indent);
    os << "</" << root->Value() << ">\n";
}

bool XmlLoader::do_save_document(RootTreeElement::SPtr root,
                                 const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "<?xml version=\"1.0\"?>\n\n";

    write_element(file, root.get());

    return true;
}



static void indent(std::ostream& out, int depth)
{
    for (int i = 0; i < depth; ++i)
        out << "    "; // 4 spaces
}

static void serializeNode(TreeElement* node,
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
        if (auto n = dynamic_cast<TreeElement*>(child))
        {
            serializeNode(n, out, depth + 1);
            out << "\n";
        }
        else if (auto comment = dynamic_cast<CommentTreeElement*>(child))
        {
            indent(out, depth + 1);
            out << "<!-- " << comment->Value() << " -->\n";
        }
        else if (dynamic_cast<NewLineTreeElement*>(child))
        {
            out << "\n"; // preserve blank line
        }
    }

    indent(out, depth);
    out << "</" << node->Value() << ">";
}

static std::string serializeNodeToString(TreeElement* node)
{
    std::ostringstream out;
    serializeNode(node, out, 0);
    return out.str();
}

static bool sameIdentity(TreeElement* a, TreeElement* b) {
    return a->Value() == b->Value() && a->getBind() == b->getBind();
}

static TreeElement* findEquivalentChild(TreeElement* parentSaved,TreeElement* childLoaded) {
    for (auto child : parentSaved->childs(true))
    {
        if (sameIdentity(child, childLoaded))
            return child;
    }
    return nullptr;
}

static void mergeAttributs(TreeElement* loaded,TreeElement* saved) {
    for (auto attrLoaded : loaded->attributes(true)) {
        if (attrLoaded->getBind()) continue; //do not resave attributes that was binded (may have been deleted)
        if (saved->Attribute(attrLoaded->Value())) continue;

        saved->addAttribute(attrLoaded->Value(),attrLoaded->get())->bind(attrLoaded->getBind());
    }
}

static void mergeNode(TreeElement* loaded,TreeElement* saved) {
    if (!loaded || !saved) return;

    // merge attributs
    mergeAttributs(loaded, saved);

    BaseTreeElement* lastInsertedInSaved = nullptr;

    for (auto childLoadedBase : loaded->all_childs(true)) {
        // ----------------------------
        // CAS 1 : Commentaire
        // ----------------------------
        if (auto comment = dynamic_cast<CommentTreeElement*>(childLoadedBase)) {
            auto inserted = saved->addCommentAfter(comment->Value(), lastInsertedInSaved);
            lastInsertedInSaved = inserted;
            continue;
        }

        // ----------------------------
        // CAS 2 : NewLine
        // ----------------------------
        if (dynamic_cast<NewLineTreeElement*>(childLoadedBase)) {
            auto inserted = saved->addTextAfter(lastInsertedInSaved);
            lastInsertedInSaved = inserted;
            continue;
        }

        // ----------------------------
        // CAS 3 : TreeElement
        // ----------------------------
        auto childLoaded = dynamic_cast<TreeElement*>(childLoadedBase);

        if (!childLoaded) continue;

        TreeElement* equivalent = findEquivalentChild(saved, childLoaded);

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

                BaseTreeElement* inserted = nullptr;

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


RootTreeElement::SPtr XmlLoader::incremental_save(RootTreeElement::SPtr loaded,RootTreeElement::SPtr saved) {
    mergeNode(loaded.get(), saved.get());
    return saved;
}


}
