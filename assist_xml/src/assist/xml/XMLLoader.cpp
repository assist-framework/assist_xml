#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XMLFactory.h>
#include <assist/xml/XmlLoader.h>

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
            TreeElement* te = element->createChild(e->Value());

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

        case TiXmlNode::TINYXML_TEXT:
        {
            // Texte → newline / indentation
            const char* txt = child->Value();
            element->addNewline(txt ? txt : "");
            break;
        }

        default:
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

RootTreeElement::SPtr XmlLoader::load_document(const std::string filename)
{
    TiXmlDocument doc;
    if (!doc.LoadFile(filename))
    {
        return NULL;
    }

    TiXmlElement *rootElement = doc.RootElement();
    if (rootElement == NULL) return NULL;

    auto root = RootTreeElement::create(rootElement->Value());
    recursive_load_from_xml(root.get(), rootElement);

    core::Context::getRootContext()->internalData().set<RootTreeElement>(root);

    return root;
}

static void recursive_save_to_xml(const TreeElement * root, TiXmlElement *rootXml)
{
    for (auto it = root->attributes().cbegin(); it != root->attributes().cend(); it++)
    {
        rootXml->SetAttribute((*it)->Value().c_str(), (*it)->get().c_str());
    }

    for (auto it = root->childs().cbegin(); it != root->childs().cend(); it++)
    {
        TreeElement * e = (*it);

        if (dynamic_cast<CommentTreeElement*>(e))
        {
            TiXmlComment t(e->Value().c_str());
            rootXml->InsertEndChild(t);
        }
        else if (dynamic_cast<NewLineTreeElement*>(e))
        {

            class TiXmlNewLine : public TiXmlText
            {
            public:
                TiXmlNewLine() : TiXmlText("") {}

                void Print(FILE *cfile, int) const override
                {
                    fprintf(cfile, "\n");
                }

                TiXmlNode *Clone() const override
                {
                    TiXmlNewLine *clone = new TiXmlNewLine();
                    return clone;
                }
            };

            TiXmlNewLine t;
            rootXml->InsertEndChild(t);
        }
        else
        {
            TiXmlElement child(e->Value());
            recursive_save_to_xml(e, &child);
            rootXml->InsertEndChild(child);
        }
    }
}

bool XmlLoader::save_document(RootTreeElement::SPtr root, const std::string filename)
{
    TiXmlDocument xmlDoc;

    TiXmlDeclaration decl(VERSION, "", "");
    xmlDoc.InsertEndChild(decl);


    TiXmlElement node(root->Value().c_str());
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
