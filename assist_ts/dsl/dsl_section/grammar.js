module.exports = grammar({

    name: "grammar_section",

    rules: {

        source_file: $ => repeat($.section),

        section: $ => seq(
            "@",
            field("name", $.identifier),
            ":",
            field("content", $.content)
        ),

        content: $ =>
            repeat1(choice(
                $.text_line,
                $.empty_line
            )),

        text_line: _ =>
            token(prec(-1, /[^\n@][^\n]*/)),

        empty_line: _ =>
            token(/\n/),

        identifier: _ =>
            /[A-Za-z_][A-Za-z0-9_]*/
    }
});
