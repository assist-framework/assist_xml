#include <iostream>
#include <tinyxml.h>
#include <assist/xml/XmlLoader.h>
#include <sstream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <assist/ast/AstPluginState.h>

#define VERSION "2.0"

namespace assist::xml {

static std::string parse_required_plugin_name(TiXmlElement* e) {
    std::string plugin;
    for (const TiXmlAttribute* attr = e->FirstAttribute(); attr; attr = attr->Next()) {
        if (!strcmp(attr->Name(),"plugin") || !strcmp(attr->Name(),"pluginName"))
            plugin = attr->ValueStr();
        else if (!strcmp(attr->Name(),"name"))
            continue;
        else
            std::cerr << "[XML] Cannot parse attribute " << attr->Name() << " in RequiredPlugin" << std::endl;
    }
    return plugin;
}

static void parse_required_plugin(ast::AstRootElement * root, TiXmlElement* e) {
    if (!root) return;
    const auto plugin = parse_required_plugin_name(e);
    if (plugin.empty()) return;

    ast::AstPluginState::addModelPlugin(root, plugin);
    ast::AstPluginState::loadPlugin(plugin);
}

static std::string parse_legacy_view_plugin_name(TiXmlElement* e) {
    const char* name = e ? e->Attribute("name") : nullptr;
    return name ? std::string(name) : std::string{};
}

ast::AstAttribute::SPtr parseAttribute(const std::string& name,const std::string& value) {
    auto attr = ast::AstAttribute::create(name);

    // An explicitly empty XML attribute is still a value. In particular it
    // must clear string/default fields and bind to the existing parameter,
    // rather than being reported as an unknown attribute by the AST loader.
    if (value.empty()) {
        attr->setValue(value);
        return attr;
    }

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

void parse_section(ast::AstSectionElement * elmt, TiXmlNode * xmlNode) {
    if (! xmlNode) return;

    if (xmlNode->Type() == TiXmlNode::TINYXML_ELEMENT) {
        auto xmlElmt = xmlNode->ToElement();

        // Older ASSIST scene saves wrapped typed data in a generic DataNode
        // element and stored the actual factory class in the `classname`
        // attribute.  Recreate that typed node instead of asking the factory
        // for a (non-existent) component literally named DataNode.
        const char* serializedClassname =
            !strcmp(xmlNode->Value(), "DataNode")
                ? xmlElmt->Attribute("classname")
                : nullptr;
        std::string classname = serializedClassname
            ? serializedClassname
            : xmlNode->Value();
        auto ast_child = ast::AstNodeElement::create(classname);
        for (const TiXmlAttribute* attr = xmlElmt->FirstAttribute(); attr; attr = attr->Next()) {
            if (serializedClassname && !strcmp(attr->Name(), "classname"))
                continue;
            // `id` was an object-identity token emitted by the legacy XML
            // serializer, not a user-facing component parameter.  Modern AST
            // connections are name/path based, so forwarding it would only
            // create a spurious unknown-attribute error on every restored node.
            if (!strcmp(attr->Name(), "id"))
                continue;
            // Empty image/buffer DataNodes were serialized with value="" even
            // though those opaque data types deliberately expose no textual
            // value field.  Their default-constructed empty value is identical.
            if (serializedClassname &&
                !strcmp(attr->Name(), "value") &&
                attr->ValueStr().empty())
                continue;
            auto ast_attribute = parseAttribute(attr->Name(),attr->ValueStr());
            if (ast_attribute) ast_child->addAttribute(ast_attribute);
        }
        elmt->addChild(ast_child);

        auto section = ast::AstSectionElement::create();
        for (TiXmlNode* child = xmlElmt->FirstChild(); child; child = child->NextSibling()) {
            parse_section(section.get(),child);
        }
        if (section->getChilds().size()) ast_child->addSection(section);
    } else if (xmlNode->Type() == TiXmlNode::TINYXML_COMMENT) {
        elmt->addChild(ast::AstCommentElement::create(xmlNode->ValueStr()));
    } else if (xmlNode->Type() == TiXmlNode::TINYXML_UNKNOWN) {
        if (xmlNode->ValueStr() == "?EMPTY_LINE?") {
            elmt->addChild(ast::AstNewLineElement::create());
        }
    } else if (xmlNode->Type() == TiXmlNode::TINYXML_TEXT) {
        // SOFA scene XML is element/attribute based: text nodes between scene
        // objects (including remnants of old comments) carry no simulation
        // semantics and were ignored by the historical SOFA XML loader.
        // Preserve that behavior without turning an otherwise complete load
        // into an actionable stderr failure.
    } else {
        std::cerr << "[XML Loader] XML type " << xmlNode->Type() << " not handeled" << std::endl;
    }

}

void parse_data(ast::AstSectionElement* section, TiXmlElement* xmlNode) {
    // Embedded XML sections (including file-backed .flow/.scn wrappers) need
    // their plugin directives resolved before any component is instantiated.
    // Do this in a first pass so RequiredPlugin may appear anywhere under the
    // XML root, then omit the directive itself from the component AST.
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() != TiXmlNode::TINYXML_ELEMENT ||
            strcmp(child->Value(),"RequiredPlugin"))
            continue;

        const auto plugin = parse_required_plugin_name(child->ToElement());
        if (!plugin.empty() && !ast::AstPluginState::loadPlugin(plugin))
            std::cerr << "[XML] Cannot load required plugin " << plugin << std::endl;
    }

    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() == TiXmlNode::TINYXML_ELEMENT &&
            !strcmp(child->Value(),"RequiredPlugin"))
            continue;

        parse_section(section,child);
    }
}

void parse_internal_data(ast::AstInternalDataElement* elmt, TiXmlElement* xmlNode) {
    for (const TiXmlAttribute* attr = xmlNode->FirstAttribute(); attr; attr = attr->Next()) {
        // A Data View source is a model connection, even though its owner
        // lives in the view-only InternalData tree.
        auto ast_attribute = !strcmp(xmlNode->Value(), "__data_view__") &&
                                     !strcmp(attr->Name(), "source")
            ? parseAttribute(attr->Name(), attr->ValueStr())
            : ast::AstAttribute::create(attr->Name());
        if (strcmp(xmlNode->Value(), "__data_view__") || strcmp(attr->Name(), "source"))
            ast_attribute->setValue(attr->ValueStr());
        elmt->addAttribute(ast_attribute);
    }

    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() != TiXmlNode::TINYXML_ELEMENT) continue;

        auto ast_child = ast::AstInternalDataElement::create(child->Value());
        parse_internal_data(ast_child.get(),child->ToElement());
        elmt->addChild(ast_child);
    }
}

static void load_root_from_xml(ast::AstRootElement * root, TiXmlNode* xmlNode) {
    auto section = ast::AstSectionElement::create();
    root->addSection(section);

    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() == TiXmlNode::TINYXML_ELEMENT && ! strcmp(child->Value(),"RequiredPlugin")) parse_required_plugin(root,child->ToElement());
        else if (child->Type() == TiXmlNode::TINYXML_ELEMENT && ! strcmp(child->Value(),"DataNode")) parse_data(section.get(),child->ToElement());
        else parse_section(section.get(),child);
    }
}

static void load_internal_data_from_xml(ast::AstInternalDataContainer * root, TiXmlNode* xmlNode) {
    // View files can contain GUI/internal-data types supplied by view plugins.
    // Load every RequiredPlugin before constructing any of those AST elements,
    // so their factories are registered before AstLoadFactory restores the view.
    // The legacy __assist_plugin__ marker is accepted for compatibility with
    // view files written by the first metadata-persistence implementation.
    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() != TiXmlNode::TINYXML_ELEMENT) continue;

        const bool required = !strcmp(child->Value(), "RequiredPlugin");
        const bool legacy = !strcmp(child->Value(), ast::AstPluginState::ViewPluginNodeName);
        if (!required && !legacy) continue;

        const auto plugin = required
            ? parse_required_plugin_name(child->ToElement())
            : parse_legacy_view_plugin_name(child->ToElement());
        if (!plugin.empty() && !ast::AstPluginState::loadPlugin(plugin))
            std::cerr << "[XML] Cannot load required view plugin " << plugin << std::endl;
    }

    for (TiXmlNode* child = xmlNode->FirstChild(); child; child = child->NextSibling()) {
        if (child->Type() != TiXmlNode::TINYXML_ELEMENT) continue;

        // Plugin declarations are loader directives, not InternalData objects.
        // Never pass them to AstLoadFactory as components.
        if (!strcmp(child->Value(), "RequiredPlugin") ||
            !strcmp(child->Value(), ast::AstPluginState::ViewPluginNodeName))
            continue;

        std::string classname = child->Value();
        auto ast_child = ast::AstInternalDataElement::create(classname);
        parse_internal_data(ast_child.get(),child->ToElement());
        root->addChild(ast_child);
    }
}

static void write_indent(std::ostream& os, int indent)
{
    for (int i = 0; i < indent; ++i)
        os << "    ";
}

// Escape complete AST attribute values after assembling connection/proxy tokens.
// XML character references preserve tabs and newlines on the next TinyXML read.
static void write_xml_attribute_value(std::ostream& os, const std::string& value)
{
    for (char c : value) {
        switch (c) {
        case '&':  os << "&amp;";  break;
        case '<':  os << "&lt;";   break;
        case '>':  os << "&gt;";   break;
        case '"':  os << "&quot;"; break;
        case '\'': os << "&apos;"; break;
        case '\t': os << "&#9;";   break;
        case '\n': os << "&#10;";  break;
        case '\r': os << "&#13;";  break;
        default:   os << c;       break;
        }
    }
}

static std::string serialize_attribute(const ast::AstAttribute* attr)
{
    std::ostringstream ss;
    bool first = true;

    auto append = [&](const std::string& token)
    {
        if (token.empty())
            return;

        if (!first)
            ss << ";";

        first = false;
        ss << token;
    };

    // Connexions
    for (const auto& c : attr->getConnectionPaths())
    {
        if (c.node_attribute.empty())
            append("~" + c.path_node);
        else
            append("~" + c.path_node + "." + c.node_attribute);
    }

    // Proxy
    if (attr->isInProxyExport())
        append("#in:" + attr->getInProxyExport());

    if (attr->isOutProxyExport())
        append("#out:" + attr->getOutProxyExport());

    // Multiplex
    if (attr->isInMultiplexExport())
        append("}in:" + attr->getInMultiplexExport());

    if (attr->isOutMultiplexExport())
        append("}out:" + attr->getOutMultiplexExport());

    // Valeur (optionnelle, toujours en dernier)
    if (attr->hasValue())
        append(attr->getValue());

    return ss.str();
}

static void write_internal_data(std::ostream& os,
                                const ast::AstInternalDataElement* node,
                                int indent)
{
    write_indent(os, indent);

    os << "<" << node->getClassName();

    std::vector<std::pair<std::string, ast::AstAttribute::SPtr>> attributes(
        node->getAttributes().begin(), node->getAttributes().end());
    std::sort(attributes.begin(), attributes.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    for (const auto& [name, attr] : attributes)
    {
        os << " " << name << "=\"";
        write_xml_attribute_value(os,
            node->getClassName() == "__data_view__" && name == "source"
                ? serialize_attribute(attr.get()) : attr->getValue());
        os << "\"";
    }

    if (node->getChilds().empty())
    {
        os << "/>\n";
        return;
    }

    os << ">\n";

    for (const auto& child : node->getChilds())
        write_internal_data(os, child.get(), indent + 1);

    write_indent(os, indent);
    os << "</" << node->getClassName() << ">\n";
}

static bool write_element(std::ostream& os,const ast::AstElement* root,int indent);

// The incremental AST retains objects removed from the live graph with
// AST_RESTORED.  They must remain readable in the file, but must not be
// instantiated on its next load.  Serialize the complete inactive subtree as
// a single XML comment (not one comment per tag, which would leave children
// active).  XML comments cannot contain "--", so encode that sequence in
// the disabled payload; this is the only lossy part of the archived markup.
static void write_node_body(std::ostream& os,
                            const ast::AstNodeElement* node,
                            int indent);

static void write_node(std::ostream& os,
                       const ast::AstNodeElement* node,
                       int indent)
{
    if (node->getStatus() == ast::AstElement::AST_RESTORED) {
        std::ostringstream archived;
        write_node_body(archived, node, indent);
        std::string xml = archived.str();
        std::size_t pos = 0;
        while ((pos = xml.find("--", pos)) != std::string::npos) {
            xml.replace(pos, 2, "- -");
            pos += 3;
        }
        write_indent(os, indent);
        os << "<!-- Inactive component (incremental AST):\n"
           << xml;
        if (xml.empty() || xml.back() != '\n')
            os << '\n';
        write_indent(os, indent);
        os << "-->\n";
        return;
    }

    write_node_body(os, node, indent);
}

static void write_node_body(std::ostream& os,
                            const ast::AstNodeElement* node,
                            int indent)
{
    write_indent(os, indent);

    os << "<" << node->getClassName();

//    if (!node->getTemplateName().empty())
//        os << " template=\"" << node->getTemplateName() << "\"";

    // if (!node->getNamespaceName().empty())
        // os << " namespace=\"" << node->getNamespaceName() << "\"";

    std::vector<std::pair<std::string, ast::AstAttribute::SPtr>> attributes(
        node->getAttributes().begin(), node->getAttributes().end());
    std::sort(attributes.begin(), attributes.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    for (const auto& [name, attr] : attributes)
    {
        // The AST can also contain a qualified SofaRoot route. In XML,
        // its public export is represented on the corresponding Data field
        // by #in/#out or }in/}out, never as an XML attribute named /path.
        if (!name.empty() && name.front() == '/' &&
            (attr->isInProxyExport() || attr->isOutProxyExport() ||
             attr->isInMultiplexExport() || attr->isOutMultiplexExport()))
            continue;
        os << " " << name << "=\"";
        write_xml_attribute_value(os, serialize_attribute(attr.get()));
        os << "\"";
    }

    if (node->getSections().empty())
    {
        os << "/>\n";
        return;
    }

    os << ">\n";

    for (auto s : node->getSections()) {
        write_element(os,s.get(),indent+1);
    }

    write_indent(os, indent);
    os << "</" << node->getClassName() << ">\n";
}

void write_plugins(std::ostream& os, const ast::AstRootElement * root, int indent) {
    const auto plugins = ast::AstPluginState::modelPlugins(root);
    for (const auto & plugin : plugins) {
        write_indent(os, indent);
        os << "<RequiredPlugin plugin=\"";
        write_xml_attribute_value(os, plugin);
        os << "\" />" << std::endl;
    }
    if (!plugins.empty())
        os << std::endl;
}

bool write_element(std::ostream& os,const ast::AstElement* root, int indent) {
    if (auto scene = root->is<ast::AstRootElement>())
    {
        // Model plugin declarations are serialized from the model AST itself.
        // Never rescan all loaded libraries here: that would leak view/silent
        // plugins into the model file.
        write_plugins(os,scene,indent);

        for (const auto& section : scene->getSections()) {
            if (section && ast::AstPluginState::isModelPluginSection(section->getSectionName()))
                continue;
            write_element(os, section.get(), indent);
        }

        return true;
    }

    if (auto node = root->is<ast::AstNodeElement>())
    {
        write_node(os, node, indent);
        return true;
    }

    if (auto section = root->is<ast::AstSectionElement>())
    {
        // The surrounding TS writer already owns the newline after `@xml [`
        // and before `]`.  Whitespace-only AST elements at the fragment
        // boundaries would otherwise be parsed back as new XML blank lines
        // and grow by one line on every save/reload cycle.
        const auto& children = section->getChilds();
        auto first = children.begin();
        auto last = children.end();
        while (first != last && (*first)->is<ast::AstNewLineElement>()) ++first;
        while (first != last && (*std::prev(last))->is<ast::AstNewLineElement>()) --last;
        for (auto it = first; it != last; ++it)
            write_element(os,it->get(),indent);
        return true;
    }

    if (auto container = root->is<ast::AstInternalDataContainer>())
    {
        // Keep view dependencies human-readable and consistent with FLOW/XML:
        // required view plugins are emitted first as RequiredPlugin directives.
        bool wrotePlugin = false;
        for (const auto& child : container->getChilds()) {
            if (!ast::AstPluginState::isViewPluginElement(child.get()))
                continue;
            const auto name = child->getAttribute("name");
            if (!name || !name->hasValue() || name->getValue().empty())
                continue;
            write_indent(os, indent);
            os << "<RequiredPlugin plugin=\"";
            write_xml_attribute_value(os, name->getValue());
            os << "\" />" << std::endl;
            wrotePlugin = true;
        }
        if (wrotePlugin)
            os << std::endl;

        for (const auto& child : container->getChilds()) {
            if (!ast::AstPluginState::isViewPluginElement(child.get()))
                write_internal_data(os, child.get(), indent);
        }

        return true;
    }

    if (auto data = root->is<ast::AstInternalDataElement>())
    {
        write_internal_data(os, data, indent);
        return true;
    }

    if (auto comment = root->is<ast::AstCommentElement>())
    {
        os << "<!--" << comment->getComment() << "-->" << std::endl;
        return true;
    }

    if (root->is<ast::AstNewLineElement>())
    {
        os << std::endl;;
        return true;
    }

    std::cerr << "[XML] Unsupported AST element type: "
              << root->getTypeInfo().name() << std::endl;

    return false;
}

static std::string preprocess_file(std::istream& in) {
    std::ostringstream out;
    std::string line;

    char quote = 0;
    bool inTag = false;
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

            if (quote) {
                if (c == quote) quote = 0;
            } else if (c == '<') {
                inTag = true;
            } else if (c == '>') {
                inTag = false;
            } else if (inTag && (c == '"' || c == '\'')) {
                quote = c;
            }
        }

        bool isEmpty = std::all_of(line.begin(), line.end(), [](unsigned char c) {
            return std::isspace(c);
        });

        if (isEmpty && !quote && !inTag)
        {
            out << "<?EMPTY_LINE?>\n";
        }
        else
        {
            out << line << "\n";
        }
    }

    return out.str();
}

bool XmlLoader::readFragment(std::istream& in, ast::AstSectionElement* section) {
    if (!section) return false;
    const std::string xml = preprocess_file(in);
    if (xml.empty()) return false;

    // TinyXML reads one document root. The @xml grammar is a *fragment*:
    // its top-level DefaultAnimationLoop, MechanicalObject and Node entries
    // are siblings, not children of the first element. Wrap them only for
    // parsing, then expose every actual entry to SofaRoot::load_tree().
    const std::string wrapped = "<Node>\n" + xml + "\n</Node>\n";
    TiXmlDocument doc;
    doc.Parse(wrapped.c_str());
    if (doc.Error() || !doc.RootElement()) {
        std::cerr << "[XML] Invalid embedded @xml fragment at line "
                  << doc.ErrorRow() << ", column " << doc.ErrorCol()
                  << ": " << doc.ErrorDesc() << std::endl;
        return false;
    }

    parse_data(section, doc.RootElement());
    return true;
}

bool XmlLoader::readDocumentWithRoot(std::istream& in,
                                     ast::AstSectionElement* section) {
    if (!section) return false;
    const std::string xml = preprocess_file(in);
    if (xml.empty()) return false;
    TiXmlDocument doc;
    doc.Parse(xml.c_str());
    auto* documentRoot = doc.Error() ? nullptr : doc.RootElement();
    if (!documentRoot) {
        std::cerr << "[XML] Invalid legacy SOFA document at line "
                  << doc.ErrorRow() << ": " << doc.ErrorDesc() << std::endl;
        return false;
    }

    // Register root-level RequiredPlugin directives before the AST loader
    // creates any sibling components. The root element itself is preserved
    // so AST_SofaRoot can apply name/dt/gravity to the existing SOFA root.
    for (TiXmlNode* child = documentRoot->FirstChild();
         child; child = child->NextSibling()) {
        if (child->Type() != TiXmlNode::TINYXML_ELEMENT ||
            std::strcmp(child->Value(), "RequiredPlugin") != 0)
            continue;
        const auto name = parse_required_plugin_name(child->ToElement());
        if (!name.empty() && !ast::AstPluginState::loadPlugin(name))
            std::cerr << "[XML] Cannot load required plugin " << name << std::endl;
    }
    parse_section(section, documentRoot);
    return true;
}

bool XmlLoader::read(std::istream& in, ast::AstElement * ast_root) {
    std::string xml = preprocess_file(in);

    if (xml.empty()) return false;

    TiXmlDocument doc;
    doc.Parse(xml.c_str());
    if (doc.Error()) {
        std::cerr << "TinyXML error at line " << doc.ErrorRow()
                  << ", column " << doc.ErrorCol() << ": "
                  << doc.ErrorDesc() << std::endl;
        return false;
    }

    TiXmlElement* rootXMLElement = doc.RootElement();
    if (!rootXMLElement) return false;

    if (auto ast = ast_root->is<ast::AstRootElement>()) load_root_from_xml(ast,rootXMLElement);
    else if (auto ast = ast_root->is<ast::AstInternalDataContainer>()) load_internal_data_from_xml(ast,rootXMLElement);
    else if (auto ast = ast_root->is<ast::AstSectionElement>()) parse_data(ast,rootXMLElement); // consume first node
    else std::cerr << "[XML] " << ast_root->getTypeInfo() << " is not handeled in the xml parser" << std::endl;

    return ast_root;
}

bool XmlLoader::write(std::ostream& os, const ast::AstElement *root,unsigned indent) {
    // A nested @xml AST section is an XML fragment owned by its parent
    // (e.g. a SofaRoot). Adding an XML declaration and another <Node> here
    // would change the hierarchy and invalidate resolved connection paths.
    if (root && root->is<ast::AstSectionElement>())
        return write_element(os, root, static_cast<int>(indent));

    write_indent(os,indent);
    os << "<?xml version=\"1.0\"?>\n\n";

    write_indent(os,indent);
    os << "<Node>\n";

    bool res = write_element(os, root,indent+1);

    write_indent(os,indent);
    os << "</Node>\n";
    return res;
}

bool XmlLoader::writeWithSourceRoot(std::ostream& os,
                                    const ast::AstElement* element,
                                    unsigned indent)
{
    const auto* section = element ? element->is<ast::AstSectionElement>() : nullptr;
    if (!section || !section->hasSourceText())
        return write(os, element, indent);

    // XmlLoader::read(AstSectionElement) deliberately flattens the document
    // root and places only its children in the AST. That is appropriate for
    // loading into SofaRoot, but writing the children as an XML *fragment*
    // destroys the surrounding <Node name="root" ...> and all its attributes.
    std::istringstream input(section->getSourceText());
    TiXmlDocument source;
    const auto xml = preprocess_file(input);
    source.Parse(xml.c_str());
    const auto* sourceRoot = source.Error() ? nullptr : source.RootElement();
    if (!sourceRoot || std::string(sourceRoot->Value()) != "Node")
        return write(os, element, indent);

    TiXmlElement opening(sourceRoot->Value());
    for (const TiXmlAttribute* attr = sourceRoot->FirstAttribute();
         attr; attr = attr->Next())
        opening.SetAttribute(attr->Name(), attr->Value());

    TiXmlPrinter printer;
    opening.Accept(&printer);
    const std::string markup = printer.Str();
    const auto close = markup.rfind("/>");
    if (close == std::string::npos)
        return false;

    write_indent(os, static_cast<int>(indent));
    os << markup.substr(0, close) << ">\n";
    if (!write(os, section, indent + 1))
        return false;
    write_indent(os, static_cast<int>(indent));
    os << "</Node>\n";
    return static_cast<bool>(os);
}

int xmlParser = ast::AstParserRegistry::registerParser<XmlLoader>();

}
