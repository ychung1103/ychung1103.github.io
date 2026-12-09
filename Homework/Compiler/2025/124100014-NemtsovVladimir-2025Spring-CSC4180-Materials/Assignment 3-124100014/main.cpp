#include <grammar_table_builder.hpp>
#include <parser.hpp>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <grammar_file_path>" << std::endl;
        return 1;
    }

    try {
        GrammarTableBuilder grammar_table_builder;
        grammar_table_builder.build_table(argv[1]);
        grammar_table_builder.print_production_rules();

        grammar_table_builder.build_first_set();
        grammar_table_builder.build_follow_set();

        std::cout << "FIRST Sets:" << std::endl;
        grammar_table_builder.print_first_set();

        std::cout << "FOLLOW Sets:" << std::endl;
        grammar_table_builder.print_follow_set();

        std::cout << "Parsing Table:" << std::endl;
        grammar_table_builder.print_parsing_table();

        Parser parser;
        parser.add_parse_table(argv[1]);
        std::vector<std::string> input = {"int", "id", "(", ")", "{", "id" , "+", "id", "return", "intliteral", "}", "$"}; 
        parser.parse(input);
        parser.get_syntax_tree()->print_tree();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}