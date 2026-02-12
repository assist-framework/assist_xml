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

    while (std::getline(in, line))
    {
        // ligne vide OU contenant uniquement des espaces/tabs
        if (std::all_of(line.begin(), line.end(), [](unsigned char c) {
                return std::isspace(c);
            }))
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

    if (children.size() == 0)
    {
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

std::string serialize(RootTreeElement::SPtr root)
{
    std::ostringstream out;

    out << "<?xml version=\"2.0\" ?>\n";

    serializeNode(root.get(), out, 0);

    return out.str();
}

// utilitaire pour vérifier si un bind existe plus loin dans saved
static bool savedContainsBind(const Range<BaseTreeElement>& savedRange, void* bind)
{
    for (auto it = savedRange.begin(); it != savedRange.end(); ++it)
    {
        if (auto node = dynamic_cast<TreeElement*>(*it))
        {
            if (node->getBind() == bind)
                return true;
        }
    }
    return false;
}

static TreeElement* mergeNode(TreeElement* loaded,
                              TreeElement* saved,
                              TreeElement* parent,
                              bool isRoot = false)
{
    TreeElement* result = isRoot
        ? parent
        : parent->addChild(saved->Value());

    result->bind(saved->getBind());

    // ---------------- Attributes ----------------
    std::set<std::string> used;
    for (auto aSaved : saved->attributes(true))
    {
        auto attr = result->addAttribute(aSaved->Value(), aSaved->get());
        attr->bind(aSaved->getBind());
        used.insert(aSaved->Value());
    }

    for (auto aLoaded : loaded->attributes(true))
    {
        if (!used.count(aLoaded->Value()))
        {
            auto attr = result->addAttribute(aLoaded->Value(), aLoaded->get());
            attr->bind(aLoaded->getBind());
        }
    }

    // ---------------- Index saved children by bind ----------------
    std::unordered_multimap<void*, TreeElement*> savedByBind;
    std::vector<TreeElement*> savedNoBind;
    for (auto c : saved->all_childs(true))
    {
        if (auto node = dynamic_cast<TreeElement*>(c))
        {
            if (node->getBind())
                savedByBind.insert({node->getBind(), node});
            else
                savedNoBind.push_back(node);
        }
    }

    std::set<TreeElement*> usedSaved;

    // ---------------- Traverse loaded children ----------------
    for (auto c : loaded->all_childs(true))
    {
        if (dynamic_cast<CommentTreeElement*>(c))
        {
            result->addComment(c->Value());
            continue;
        }
        if (dynamic_cast<NewLineTreeElement*>(c))
        {
            result->addNewLine();
            continue;
        }

        auto lNode = dynamic_cast<TreeElement*>(c);
        if (!lNode) continue;

        bool merged = false;
        if (lNode->getBind())
        {
            auto range = savedByBind.equal_range(lNode->getBind());
            for (auto it = range.first; it != range.second; ++it)
            {
                TreeElement* sNode = it->second;
                // match bind + value
                if (sNode->Value() == lNode->Value() && !usedSaved.count(sNode))
                {
                    mergeNode(lNode, sNode, result);
                    usedSaved.insert(sNode);
                    merged = true;
                    break;
                }
            }
        }

        if (!merged)
        {
            // Node supprimé → commenter
            result->addComment(serializeNodeToString(lNode));
        }
    }

    // ---------------- Add remaining saved children ----------------
    for (auto c : saved->all_childs(true))
    {
        auto sNode = dynamic_cast<TreeElement*>(c);
        if (!sNode) continue;

        // check if already merged
        if (sNode->getBind() && usedSaved.count(sNode)) continue;

        // Nouveau node → copier complètement
        TreeElement* copy = result->addChild(sNode->Value());
        copy->bind(sNode->getBind());

        // Recursively copy attributes
        for (auto a : sNode->attributes(true))
        {
            auto attr = copy->addAttribute(a->Value(), a->get());
            attr->bind(a->getBind());
        }

        // Recursively copy children
        for (auto child : sNode->all_childs(true))
        {
            if (auto t = dynamic_cast<TreeElement*>(child))
                mergeNode(new TreeElement(*t), t, copy); // copy child
            else if (auto com = dynamic_cast<CommentTreeElement*>(child))
                copy->addComment(com->Value());
            else if (dynamic_cast<NewLineTreeElement*>(child))
                copy->addNewLine();
        }
    }

    return result;
}




RootTreeElement::SPtr XmlLoader::incremental_save(
        RootTreeElement::SPtr loaded,
        RootTreeElement::SPtr saved)
{
    auto result = RootTreeElement::create(saved->Value());
    mergeNode(loaded.get(), saved.get(), result.get(), true);
    return result;
}


}
