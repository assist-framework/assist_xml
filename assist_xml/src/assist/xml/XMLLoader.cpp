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


static void recursive_save_to_xml(TreeElement * root, TiXmlElement *rootXml) {
    for (auto e : root->all_childs()) {
        if (auto c = dynamic_cast<TreeElement*>(e)) {
            TiXmlElement child(e->Value());

            for (auto attr : c->attributes()) {
                rootXml->SetAttribute(attr->Value().c_str(), attr->get().c_str());
            }

            recursive_save_to_xml(c, &child);
            rootXml->InsertEndChild(child);
        } else if (dynamic_cast<CommentTreeElement*>(e)) {
            TiXmlComment t(e->Value().c_str());
            rootXml->InsertEndChild(t);
        } else if (dynamic_cast<NewLineTreeElement*>(e)) {
            TiXmlText t(e->Value().c_str());
            rootXml->InsertEndChild(t);
        } else {
            std::cerr << "Element type non  handeled " << core::helper::NameDecoder::decodeFullName(typeid(*e)) << std::endl;
        }
    }
}

bool XmlLoader::do_save_document(RootTreeElement::SPtr root, const std::string&  filename)
{
    TiXmlDocument xmlDoc;

    TiXmlDeclaration decl(VERSION, "", "");
    xmlDoc.InsertEndChild(decl);

    TiXmlElement node(root->Value().c_str());
    for (auto attr : root->attributes()) {
        node.SetAttribute(attr->Value().c_str(), attr->get().c_str());
    }

    recursive_save_to_xml(root.get(), &node);
    xmlDoc.InsertEndChild(node);

    // // ignore first level
    // for (auto it = root->childs().cbegin(); it != root->childs().cend(); it++)
    // {
    //     TiXmlElement node((*it)->Value());
    //     recursive_save_to_xml((*it), &node);
    //     xmlDoc.InsertEndChild(node);
    // }

    return xmlDoc.SaveFile(filename);
    return false;
}

}
