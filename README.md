# assist_xml

## Overview

The `assist_xml` module provides XML serialization and deserialization capabilities for the Assist framework. It enables saving and loading of scene graphs, node configurations, and data structures to/from XML format.

## Sub-modules

### tinyXML
Embedded TinyXML library for XML parsing and generation.

### assist_xml_core
Core XML infrastructure:
- Base XML element classes
- Tree element structure for XML representation
- Connection loading utilities
- Internal data containers for XML operations

### assist_xml
High-level XML operations:
- `XmlLoader` - Main interface for loading and saving XML documents
- `XMLFactory` - Factory system for XML serialization/deserialization
- Path resolution and connectable lookup in XML context

## Features

- **Scene Serialization**: Save and load complete Assist scene graphs
- **Incremental Saving**: Support for incremental/differential XML saves
- **Path Resolution**: Resolve node and connectable paths within XML structure
- **Factory System**: Extensible factory pattern for custom type serialization
- **Connection Management**: Load and save connections between nodes

## Key Components

### XmlLoader
Main entry point for XML document operations:
```cpp
// Load a scene from XML
assist::xml::XmlLoader::load_document("scene.xml");

// Save current scene to XML
assist::xml::XmlLoader::save_document("scene.xml");
```

### Factories
- `XMLSaveFactory` - Handles serialization of types to XML
- `XMLLoadFactory` - Handles deserialization of types from XML
- `XMLGetConnectableFactory` - Retrieves connectable objects by path
- `XMLConnectFactory` - Establishes connections during loading

## File Format

Scene files use the `.xml` extension by convention. The format supports:
- Node hierarchies
- Parameter values
- Data connections
- Component configurations

## Dependencies

- `assist_core` - Core Assist framework

## Usage

The XML module is automatically initialized as a plugin. Use the loader API to save/load scenes, or extend the factories to support custom data types.
