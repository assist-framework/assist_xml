#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XmlLoader.h>
#include <fstream>
#include <sstream>

#define VERSION "2.0"

namespace assist::xml {

void recursive_load_from_xml(ast::AstElement* element, TiXmlNode* xmlNode);

static void parse_required_plugin(ast::AstElement * ast, TiXmlElement* e) {
    auto root = dynamic_cast<ast::AstRootElement*>(ast);
    if (!root) return;

    for (const TiXmlAttribute* attr = e->FirstAttribute(); attr; attr = attr->Next()) {
        if (! strcmp(attr->Name(),"plugin")) root->addPlugin(attr->ValueStr());
        else if (! strcmp(attr->Name(),"pluginName")) root->addPlugin(attr->ValueStr());
        else std::cerr << "[XML] Cannot parse attribute " << attr->Name() << " in RequiredPlugin" << std::endl;
    }
}

ast::AstAttribute::SPtr parseAttribute(const std::string& name,const std::string& value) {
    auto attr = ast::AstAttribute::create(name);

    const std::string inProx   = "#in:";
    const std::string outProx  = "#out:";
    const std::string inMPlex  = "}in:";
    const std::string outMPlex = "}out:";

    auto trim = [](std::string s) {
        auto first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            return std::string();

        auto last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    };

    size_t begin = 0;
    bool valueParsed = false;

    while (begin < value.size()) {
        size_t end = value.find(';', begin);

        std::string token = trim(value.substr(
            begin,
            end == std::string::npos ? std::string::npos : end - begin));

        if (!token.empty()) {
            if (!valueParsed &&
                token[0] != '~' &&
                token.rfind(inProx, 0) != 0 &&
                token.rfind(outProx, 0) != 0 &&
                token.rfind(inMPlex, 0) != 0 &&
                token.rfind(outMPlex, 0) != 0)
            {
                attr->setValue(token);
                valueParsed = true;
            }
            else if (token.rfind("~", 0) == 0) {
                std::string path = token.substr(1);

                auto dot = path.find('.');
                if (dot != std::string::npos)
                    attr->addConnectionPath({path.substr(0, dot), path.substr(dot + 1)});
                else
                    attr->addConnectionPath({path, ""});
            }
            else if (token.rfind(inProx, 0) == 0) {
                attr->setInProxyExport(token.substr(inProx.size()));
            }
            else if (token.rfind(outProx, 0) == 0) {
                attr->setOutProxyExport(token.substr(outProx.size()));
            }
            else if (token.rfind(inMPlex, 0) == 0) {
                attr->setInMultiplexExport(token.substr(inMPlex.size()));
            }
            else if (token.rfind(outMPlex, 0) == 0) {
                attr->setOutMultiplexExport(token.substr(outMPlex.size()));
            }
        }

        if (end == std::string::npos)
            break;

        begin = end + 1;
    }

    return attr;
}

void parse_node(ast::AstNodeContainer * elmt, TiXmlElement* xmlNode) {
    if (! xmlNode) return;

    std::string classname = xmlNode->Value();
    std::string templatename;
    std::string namespacename;

    auto ast_child = ast::AstNodeElement::create(classname,templatename,namespacename);

    for (const TiXmlAttribute* attr = xmlNode->FirstAttribute(); attr; attr = attr->Next()) {
        if (! strcmp(attr->Name(),"template")) templatename = attr->ValueStr();
        else if (! strcmp(attr->Name(),"namespace")) namespacename = attr->ValueStr();
        else {
            auto ast_attribute = parseAttribute(attr->Name(),attr->ValueStr());
            if (ast_attribute) ast_child->addAttribute(ast_attribute);
        }
    }

    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        parse_node(ast_child.get(),child->ToElement());
    }

    elmt->addChild(ast_child);
}

void parse_data(ast::AstNodeContainer* root, TiXmlElement* xmlNode) {
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        parse_node(root,child->ToElement());
    }
}

void parse_internal_data(ast::AstInternalDataElement* elmt, TiXmlElement* xmlNode) {
    for (const TiXmlAttribute* attr = xmlNode->FirstAttribute(); attr; attr = attr->Next()) {
        auto ast_attribute = parseAttribute(attr->Name(),attr->ValueStr());
        if (ast_attribute) elmt->addAttribute(ast_attribute);
    }

    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        auto ast_child = ast::AstInternalDataElement::create(child->Value());
        parse_internal_data(ast_child.get(),child->ToElement());
        elmt->addChild(ast_child);
    }
}

static void load_root_from_xml(ast::AstRootElement * root, TiXmlNode* xmlNode) {
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() == TiXmlNode::TINYXML_ELEMENT) {
            if (! strcmp(child->Value(),"RequiredPlugin")) parse_required_plugin(root,child->ToElement());
            else if (! strcmp(child->Value(),"DataNode")) parse_data(root,child->ToElement());
            else parse_node(root,child->ToElement());
        }
    }
}

static void load_internal_data_from_xml(ast::AstInternalDataContainer * root, TiXmlNode* xmlNode) {
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() == TiXmlNode::TINYXML_ELEMENT) {
            std::string classname = child->Value();
            auto ast_child = ast::AstInternalDataElement::create(classname);
            parse_internal_data(ast_child.get(),child->ToElement());
            root->addChild(ast_child);
        }
    }
}

//void recursive_load_from_xml(ast::AstElement* element, TiXmlNode* xmlNode) {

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
//}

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

bool XmlLoader::read(std::istream& in, ast::AstElement * ast_root) {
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

    if (auto ast = dynamic_cast<ast::AstRootElement*>(ast_root)) load_root_from_xml(ast,rootXMLElement);
    else if (auto ast = dynamic_cast<ast::AstInternalDataContainer *>(ast_root)) load_internal_data_from_xml(ast,rootXMLElement);
    else std::cerr << "[XML] " << ast_root->getTypeInfo() << " is not handeled in the xml parser" << std::endl;

    return ast_root;
}

bool XmlLoader::write(std::ostream& file, const ast::AstElement *root) {
    file << "<?xml version=\"1.0\"?>\n\n";

    return write_element(file, root);
}

int xmlParser = ast::AstParserRegistry::registerParser<XmlLoader>("xml",".flow;.xml;.view");

}
