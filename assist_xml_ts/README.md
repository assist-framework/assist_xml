# dsl_xml

## Overview

`dsl_xml` is a compatibility DSL allowing ASSIST models to be loaded and written using the XML format.

Unlike other DSLs integrated through `assist_ts`, `dsl_xml` does not define its own Tree-sitter grammar.

Instead, it acts as an adapter between the ASSIST DSL infrastructure and the existing XML loader.

The XML syntax is handled by the `assist_xml` module using `tinyxml`.

The purpose of this DSL is to provide a unified interface where XML documents can be treated like any other ASSIST DSL source.

---

# Architecture

The `dsl_xml` workflow is:

```
XML document
      |
      v
assist_xml / XmlLoader
      |
      v
assist_ast
      |
      v
ASSIST model
```

For writing:

```
assist_ast
      |
      v
XmlLoader
      |
      v
XML document
```

The DSL layer only provides the integration point with the common ASSIST DSL system.

---

# No Tree-sitter grammar

Unlike `dsl_assist` or `dsl_script`, `dsl_xml` does not provide a Tree-sitter grammar.

The parser registration directly associates the `"xml"` DSL identifier with an implementation based on `XmlLoader`.

Conceptually:

```
GrammarParserRegistry::registerGrammarParser<DSL_xml>(
    "xml"
);
```

When the XML DSL is selected, the loading and writing operations are delegated to the XML subsystem.

---

# Loading XML files

The `read_dsl` method converts XML content into an ASSIST AST.

The process is:

1. Retrieve the source text stored in the AST section.
2. Create an XML stream.
3. Delegate parsing to `XmlLoader`.
4. Populate the `assist_ast` representation.

Conceptually:

```
source text
    |
    v
XmlLoader::read()
    |
    v
AstElement
```

The XML parser is responsible for understanding the XML structure and creating the corresponding ASSIST elements.

---

# Writing XML files

The `write_dsl` method performs the reverse operation.

The AST is converted back into XML through `XmlLoader`.

Conceptually:

```
AstElement
    |
    v
XmlLoader::write()
    |
    v
XML output
```

This allows ASSIST models to be exported while preserving compatibility with existing XML based workflows.

---

# Integration with the DSL system

Although it does not use Tree-sitter, `dsl_xml` implements the same `BaseDSLParser` interface as other DSLs.

This provides a common abstraction:

| DSL | Parsing backend |
|---|---|
| `dsl_assist` | Tree-sitter |
| `dsl_script` | Tree-sitter |
| `dsl_plugins` | Tree-sitter |
| `dsl_xml` | TinyXML |

All of them produce or consume ASSIST representations through the same interface.

---

# Use cases

`dsl_xml` is mainly intended for:

- compatibility with existing ASSIST XML files,
- migration from XML descriptions,
- interoperability with external tools,
- exporting ASSIST models.

It allows XML based workflows to coexist with newer DSL based descriptions.

---

# Design principles

## Compatibility

Existing XML models remain usable inside the new DSL architecture.

## Unified interface

XML and Tree-sitter based DSLs share the same parser abstraction.

## Separation of concerns

XML parsing remains handled by `assist_xml`, while `dsl_xml` only provides the integration layer.

## Migration path

The adapter allows progressive migration from XML descriptions toward more expressive DSL representations.
