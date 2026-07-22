#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XmlLoader.h>
#include <fstream>
#include <sstream>

#define VERSION "2.0"

namespace assist::xml {

static void recursive_load_from_xml(ast::AstElement* element, TiXmlNode* xmlNode) {

//    // Parcours de TOUS les enfants (ordre exact conservé)
//    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling())
//    {
//        switch (child->Type())
//        {
//        case TiXmlNode::TINYXML_ELEMENT:
//        {
//            TiXmlElement* e = child->ToElement();
//            treeio::TreeElement* te = element->addChild(e->Value());

//            for (const TiXmlAttribute* attr = e->FirstAttribute(); attr; attr = attr->Next())
//                te->addAttribute(attr->Name(), attr->ValueStr());

//            recursive_load_from_xml(te, child);
//            break;
//        }

//        case TiXmlNode::TINYXML_COMMENT:
//        {
//            // Commentaire XML
//            const char* txt = child->Value();
//            element->addComment(txt ? txt : "");
//            break;
//        }

//        default:
//            element->addNewLine();
//            break;
//        }
//    }
}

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

//static void write_indent(std::ostream& os, int indent)
//{
//    for (int i = 0; i < indent; ++i)
//        os << "    "; // 4 espaces
//}

static bool write_element(std::ostream& os,const ast::AstElement* root, int indent = 0) {
//    write_indent(os, indent);
//    os << "<" << root->Value();

//    // attributs
//    for (auto attr : root->attributes(true))
//    {
//        os << " " << attr->Value()
//           << "=\"" << attr->get() << "\"";
//    }

//    auto children = root->all_childs(true);

//    if (children.empty()) {
//        os << "/>\n";
//        return;
//    }

//    os << ">\n";

//    for (auto child : children)
//    {
//        if (auto c = dynamic_cast<treeio::TreeElement*>(child))
//        {
//            write_element(os, c, indent + 1);
//        }
//        else if (auto comment = dynamic_cast<treeio::CommentTreeElement*>(child))
//        {
//            write_indent(os, indent + 1);
//            os << "<!-- " << comment->Value() << " -->\n";
//        }
//        else if (dynamic_cast<treeio::NewLineTreeElement*>(child))
//        {
//            os << "\n"; // vraie ligne vide
//        }
//    }

//    write_indent(os, indent);
//    os << "</" << root->Value() << ">\n";

    return true;
}

bool XmlLoader::read(std::istream& in, ast::AstElement *root) {
    std::string xml = preprocess_file(in);

    if (xml.empty()) return false;

    TiXmlDocument doc;
    doc.Parse(xml.c_str());
    if (doc.Error()) {
        std::cerr << "TinyXML error: " << doc.ErrorDesc() << std::endl;
        return false;
    }

    TiXmlElement* rootXMLElement = doc.RootElement();
    if (!rootXMLElement) return false;

//    for (const TiXmlAttribute* attr = rootElement->FirstAttribute(); attr; attr = attr->Next())
//        root->addAttribute(attr->Name(), attr->ValueStr());

    recursive_load_from_xml(root, rootXMLElement);

    return root;
}

bool XmlLoader::write(std::ostream& file, const ast::AstElement *root) {
    file << "<?xml version=\"1.0\"?>\n\n";

    return write_element(file, root);
}

int xmlParser = ast::AstParserRegistry::registerParser<XmlLoader>("xml","flow;xml;view");

}
