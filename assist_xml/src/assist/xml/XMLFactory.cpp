#include <assist/xml/XMLFactory.h>
#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XmlLoader.h>

#define VERSION "2.0"

namespace assist::xml
{

    XMLFactory *XMLFactory::getRoot()
    {
        static XMLFactory *root = NULL;
        if (root == NULL)
            root = new XMLFactory();
        return root;
    }

    static void recursive_load_from_xml(core::helper::TreeElement::SPtr &root, TiXmlElement *rootElement)
    {
        for (const TiXmlAttribute *attr = rootElement->FirstAttribute(); attr != 0; attr = attr->Next())
        {
            root->addAttribute(attr->Name(), attr->ValueStr());
        }

        for (TiXmlElement *e = rootElement->FirstChildElement(); e != NULL; e = e->NextSiblingElement())
        {
            core::helper::TreeElement::SPtr child = core::helper::TreeElement::create(e->Value());
            recursive_load_from_xml(child, e);
            root->insertEndChild(child);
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

    core::helper::TreeElement::SPtr XmlLoader::load_document(const std::string filename)
    {
        TiXmlDocument doc;
        if (!doc.LoadFile(filename))
        {
            return NULL;
        }

        TiXmlElement *rootElement = doc.RootElement();
        if (rootElement == NULL)
            return NULL;
        auto root = core::helper::TreeElement::create(rootElement->Value());
        recursive_load_from_xml(root, rootElement);
        return root;
    }

    static void recursive_save_to_xml(const core::helper::TreeElement::SPtr &root, TiXmlElement *rootXml)
    {
        for (auto it = root->attributes().cbegin(); it != root->attributes().cend(); it++)
        {
            rootXml->SetAttribute(it->first.c_str(), it->second.c_str());
        }

        for (auto it = root->childs().cbegin(); it != root->childs().cend(); it++)
        {
            core::helper::TreeElement::SPtr e = *it;

            if (std::dynamic_pointer_cast<assist::core::helper::CommentTreeElement>(e))
            {
                TiXmlComment t(e->Value().c_str());
                rootXml->InsertEndChild(t);
            }
            else if (std::dynamic_pointer_cast<assist::core::helper::NewLineTreeElement>(e))
            {

                class TiXmlNewLine : public TiXmlText
                {
                public:
                    TiXmlNewLine() : TiXmlText("") {}

                    void Print(FILE *cfile, int) const override
                    {
                        fprintf(cfile, "\n");
                    }

                    TiXmlNode *Clone() const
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

    bool XmlLoader::save_document(core::helper::TreeElement::SPtr root, const std::string filename)
    {
        TiXmlDocument xmlDoc;

        TiXmlDeclaration decl(VERSION, "", "");
        xmlDoc.InsertEndChild(decl);


        TiXmlElement node(root->Value().c_str());
        recursive_save_to_xml(root, &node);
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

} // namespace assist::io
