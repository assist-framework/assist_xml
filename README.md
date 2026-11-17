# Assist XML

Assist XML provides XML parsing and persistence support for ASSIST data and scene structures. It is intended for workflows that exchange structured configuration with existing XML-based tools.

`assist_xml` contains the core XML integration, while `assist_xml_ts` connects XML handling to the Tree-sitter and textual tooling layer. Loaded values remain part of the normal ASSIST graph and can be connected to components from other plugins.

Use this package when XML is an interoperability format; use the native scene formats when authoring a new ASSIST workflow from scratch.

## License

This public ASSIST module is distributed under the MIT License.
