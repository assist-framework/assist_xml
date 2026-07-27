module.exports = grammar({

    name: "grammar_assist",

    extras: $ => [ /\s+/ ],

    externals: $ => [
            $.raw_content,
            $.template
    ],

    rules: {

        source_file: $ => repeat($.assist_entry),

        assist_entry: $ => choice(
            $.node,
            $.data,
            $.connection,
            $.comment,
            $.newline,
        ),

        node: $ => seq(field("identifier",$.identifier), ":", field("type",$.type_identifier), $.newline,
                       repeat($.attribute_modifier)),

        data: $ => seq(field("identifier",$.identifier), ":", "(" , field("type",$.type_identifier), ")", $.newline,
                       repeat($.attribute_modifier)),

        connection: $ => seq($.path, "-", $.path),

        path: $ => seq(field("path_node", $.identifier), optional(seq(".", field("path_attribute",$.identifier)))),

        attribute_modifier: $ => seq(choice(
                                         $.attribute_set,
                                         $.attribute_connection,
                                         $.attribute_proxy_in,
                                         $.attribute_proxy_out,
                                         $.attribute_plex_in,
                                         $.attribute_plex_out,
                                         $.text_field
                                    ), $.newline),

        text_field: $ => seq(optional(seq("@",field("parser",$.identifier))), field("raw_content",$.raw_content), "]"),

        attribute_set: $ => choice(seq(".", field("attribute", $.identifier),"=", field("value", $.attribute_line_content)), //Single ligne attribute
                                   seq(".", field("attribute", $.identifier),"=", field("value", $.raw_content), "]")), //Multiline attribute value { VALUE }

        attribute_connection: $ => seq(".", field("attribute", $.identifier),"~", field("path", $.path)),

        attribute_proxy_in: $ => seq(".", field("attribute", $.identifier),"<=", field("identifier", $.identifier)),

        attribute_proxy_out: $ => seq(".", field("attribute", $.identifier),"=>", field("identifier", $.identifier)),

        attribute_plex_in: $ => seq(".", field("attribute", $.identifier),"{=", field("identifier", $.identifier)),

        attribute_plex_out: $ => seq(".", field("attribute", $.identifier),"=}", field("identifier", $.identifier)),

        attribute_line_content: _ => token(/[^\{\r\n][^\r\n]*/),

        identifier: _ => /[A-Za-z_][A-Za-z0-9_]*/,

        namespace: _ => /[A-Za-z_][A-Za-z0-9_]*/,

        type_identifier: $ => seq(repeat(seq($.namespace,"::")),
                                  field("class",$.identifier),
                                  optional(seq(field("template",$.template), ">"))
                                  ),

        comment: _ => token(choice(seq("//",/.*/),seq("#",/.*/))),

        newline: _ => /\r?\n/,
    }
});
