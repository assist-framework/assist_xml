#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XmlLoader.h>
#include <fstream>
#include <sstream>

#define VERSION "2.0"

namespace assist::xml {

static void recursive_load_from_xml(treeio::TreeElement* element, TiXmlNode* xmlNode) {

    // Parcours de TOUS les enfants (ordre exact conservé)
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling())
    {
        switch (child->Type())
        {
        case TiXmlNode::TINYXML_ELEMENT:
        {
            TiXmlElement* e = child->ToElement();
            treeio::TreeElement* te = element->addChild(e->Value());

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

// std::string XmlLoader::version(const std::string &filename)
// {
//     TiXmlDocument doc;
//     if (!doc.LoadFile(filename))
//         return {};

//     // find the declaration node anywhere at top level
//     TiXmlNode *node = doc.FirstChild();
//     while (node && node->Type() != TiXmlNode::TINYXML_DECLARATION)
//         node = node->NextSibling();

//     auto decl = node ? node->ToDeclaration() : nullptr;
//     if (!decl)
//         return {};

//     // copy before doc goes out of scope
//     return std::string(decl->Version());
// }

static std::string preprocess_file(std::istream& in) {
    std::ostringstream out;
    std::string line;

    bool inString = false;
    bool escape = false;

    while (std::getline(in, line))
    {
        // ---- Mise à jour de l'état string ----
        for (char c : line)
        {
            if (escape)
            {
                escape = false;
                continue;
            }

            if (c == '\\')
            {
                escape = true;
                continue;
            }

            if (c == '"')
            {
                inString = !inString;
            }
        }

        bool isEmpty = std::all_of(line.begin(), line.end(), [](unsigned char c) {
            return std::isspace(c);
        });

        if (isEmpty && !inString)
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

static void write_element(std::ostream& os,const treeio::TreeElement* root, int indent = 0)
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
        if (auto c = dynamic_cast<treeio::TreeElement*>(child))
        {
            write_element(os, c, indent + 1);
        }
        else if (auto comment = dynamic_cast<treeio::CommentTreeElement*>(child))
        {
            write_indent(os, indent + 1);
            os << "<!-- " << comment->Value() << " -->\n";
        }
        else if (dynamic_cast<treeio::NewLineTreeElement*>(child))
        {
            os << "\n"; // vraie ligne vide
        }
    }

    write_indent(os, indent);
    os << "</" << root->Value() << ">\n";
}

treeio::RootTreeElement::SPtr XmlLoader::parse(std::istream& in) {
    std::string xml = preprocess_file(in);

    if (xml.empty()) return nullptr;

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

    auto root = treeio::RootTreeElement::create(rootElement->Value());

    for (const TiXmlAttribute* attr = rootElement->FirstAttribute(); attr; attr = attr->Next())
        root->addAttribute(attr->Name(), attr->ValueStr());

    recursive_load_from_xml(root.get(), rootElement);
    return root;
}

bool XmlLoader::write(std::ostream& file,const treeio::RootTreeElement * root) {
    file << "<?xml version=\"1.0\"?>\n\n";

    write_element(file, root);

    return true;
}

int xmlParser = treeio::TreeIOParserRegistry::registerParser<XmlLoader>("xml","flow;xml;view");

}
