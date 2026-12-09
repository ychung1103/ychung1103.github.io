#ifndef GRAMMAR_TABLE_BUILDER_HPP
#define GRAMMAR_TABLE_BUILDER_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <regex>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <set>

class GrammarTableBuilder {
public:
    GrammarTableBuilder( void ): p_grammar_rules(), p_first_set(), p_follow_set(), p_parsing_table() {};

    void build_table( std::string grammar_file_path );

    void build_first_set( void );
    void build_follow_set( void );
    
    std::vector<std::string> get_first_set(const std::string& non_terminal) const;
    std::vector<std::string> get_follow_set(const std::string& non_terminal) const;
    
    std::vector<std::string> get_first_sets( void ) const;
    std::vector<std::string> get_follow_sets( void ) const;
    
    std::vector<std::vector<std::string>> get_grammar_rules(const std::string& non_terminal) const;
    
    std::unordered_map<std::string, std::vector<std::vector<std::string>>> get_all_grammar_rules( void ) const;
    std::set<std::string> compute_first(const std::string& symbol);

    void print_production_rules( void ) const;
    void print_first_set( void ) const;
    void print_follow_set( void ) const;
    void print_parsing_table( void ) const;
    bool is_terminal(const std::string& token) const;

    std::vector<std::string> get_rule(const std::string& non_terminal, const std::string& terminal) const;

private:

    std::unordered_map<std::string, std::vector<std::vector<std::string>>> p_grammar_rules;
    std::unordered_map<std::string, std::vector<std::string>> p_first_set;
    std::unordered_map<std::string, std::vector<std::string>> p_follow_set;

    std::unordered_map<std::string, std::unordered_map<std::string, std::vector<std::string>>> p_parsing_table;

    
};

#endif // GRAMMAR_TABLE_BUILDER_HPP