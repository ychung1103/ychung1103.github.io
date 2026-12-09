#ifndef PARSER_HPP
#define PARSER_HPP

#include <grammar_table_builder.hpp>
#include <tree.hpp>
#include <stack>
#include <vector>
#include <memory>

class Parser {
public:
    Parser( void ): p_parse_table(), p_syntax_tree(nullptr) {}

    void add_parse_table( std::string grammar_file_path ) { p_parse_table.build_table( grammar_file_path ); }

    void parse( const std::vector<std::string>& input );

    std::shared_ptr<Tree> get_syntax_tree() { return p_syntax_tree; }

private:

    GrammarTableBuilder p_parse_table;
    std::stack<std::string> p_stack;
    std::shared_ptr<Tree> p_syntax_tree;
};

#endif // PARSER_HPP