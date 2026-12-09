#include <grammar_table_builder.hpp>

void GrammarTableBuilder::print_production_rules( void ) const {
    for (const auto& rule : p_grammar_rules) {
        std::cout << rule.first << " ::= ";
        for (const auto& production : rule.second) {
            for (const auto& token : production) {
                std::cout << token << " ";
            }
            std::cout << "| ";
        }
        std::cout << std::endl;
    }
}

void GrammarTableBuilder::print_first_set( void ) const {
    for (const auto& first : p_first_set) {
        std::cout << "FIRST(" << first.first << ") = { ";
        for (const auto& token : first.second) {
            std::cout << token << " ";
        }
        std::cout << "}" << std::endl;
    }
}

void GrammarTableBuilder::print_follow_set( void ) const {
    for (const auto& follow : p_follow_set) {
        std::cout << "FOLLOW(" << follow.first << ") = { ";
        for (const auto& token : follow.second) {
            std::cout << token << " ";
        }
        std::cout << "}" << std::endl;
    }
}

void GrammarTableBuilder::print_parsing_table( void ) const {
    for (const auto& rule : p_parsing_table) {
        std::cout << rule.first << ":\n";
        for (const auto& production : rule.second) {
            std::cout << "  " << production.first << " ::= ";
            for (const auto& token : production.second) {
                std::cout << token << " ";
            }
            std::cout << std::endl;
        }
    }
}

bool GrammarTableBuilder::is_terminal(const std::string& token) const {
    return p_grammar_rules.find(token) == p_grammar_rules.end();
}

void GrammarTableBuilder::build_first_set( void ) {
    for (const auto& rule : p_grammar_rules) {
        const std::string& non_terminal = rule.first;
        p_first_set[non_terminal] = std::vector<std::string>();
    }

    bool updated;
    do {
        updated = false;
        for (const auto& rule : p_grammar_rules) {
            const std::string& non_terminal = rule.first;
            for (const auto& production : rule.second) {
                for (const auto& token : production) {
                    if (is_terminal(token)) {
                        if (std::find(p_first_set[non_terminal].begin(), p_first_set[non_terminal].end(), token) == p_first_set[non_terminal].end()) {
                            p_first_set[non_terminal].push_back(token);
                            updated = true;
                        }
                        break;
                    } else {
                        for (const auto& first : p_first_set[token]) {
                            if (first != " " && std::find(p_first_set[non_terminal].begin(), p_first_set[non_terminal].end(), first) == p_first_set[non_terminal].end()) {
                                p_first_set[non_terminal].push_back(first);
                                updated = true;
                            }
                        }
                        if (std::find(p_first_set[token].begin(), p_first_set[token].end(), " ") == p_first_set[token].end()) {
                            break;
                        }
                    }
                }
            }
        }
    } while (updated);
}

void GrammarTableBuilder::build_follow_set( void ) {
    for (const auto& rule : p_grammar_rules) {
        const std::string& non_terminal = rule.first;
        p_follow_set[non_terminal] = std::vector<std::string>();
    }

    p_follow_set.begin()->second.push_back("$");

    bool updated;
    do {
        updated = false;
        for (const auto& rule : p_grammar_rules) {
            const std::string& non_terminal = rule.first;
            for (const auto& production : rule.second) {
                for (size_t i = 0; i < production.size(); ++i) {
                    const std::string& token = production[i];
                    if (!is_terminal(token)) {
                        if (i + 1 < production.size()) {
                            const std::string& next_token = production[i + 1];
                            if (is_terminal(next_token)) {
                                if (next_token != " " && std::find(p_follow_set[token].begin(), p_follow_set[token].end(), next_token) == p_follow_set[token].end()) {
                                    p_follow_set[token].push_back(next_token);
                                    updated = true;
                                }
                            } else {
                                for (const auto& first : p_first_set[next_token]) {
                                    if (first != " " && std::find(p_follow_set[token].begin(), p_follow_set[token].end(), first) == p_follow_set[token].end()) {
                                        p_follow_set[token].push_back(first);
                                        updated = true;
                                    }
                                }
                                if (std::find(p_first_set[next_token].begin(), p_first_set[next_token].end(), " ") != p_first_set[next_token].end()) {
                                    for (const auto& follow : p_follow_set[non_terminal]) {
                                        if (follow != " " && std::find(p_follow_set[token].begin(), p_follow_set[token].end(), follow) == p_follow_set[token].end()) {
                                            p_follow_set[token].push_back(follow);
                                            updated = true;
                                        }
                                    }
                                }
                            }
                        } else {
                            for (const auto& follow : p_follow_set[non_terminal]) {
                                if (follow != " " && std::find(p_follow_set[token].begin(), p_follow_set[token].end(), follow) == p_follow_set[token].end()) {
                                    p_follow_set[token].push_back(follow);
                                    updated = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    } while (updated);
}

void GrammarTableBuilder::build_table( std::string grammar_file_path ) {
    std::ifstream file(grammar_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open grammar file: " + grammar_file_path);
    }

    std::string line;
    std::regex rule_regex(R"((\S+)\s*::=\s*(.+))");
    std::smatch match;

    while (std::getline(file, line)) {
        if (line == "") continue;
        if (std::regex_match(line, match, rule_regex)) {
            std::string non_terminal = match[1];
            std::string production = match[2];

            std::istringstream production_stream(production);
            std::string token;
            std::vector<std::string> production_rule;

            while (production_stream >> token) {
                production_rule.push_back(token);
            }

            p_grammar_rules[non_terminal].push_back(production_rule);
        }
    }

    build_first_set();
    build_follow_set();

    for (const auto& rule : p_grammar_rules) {
        const std::string& non_terminal = rule.first;
        for (const auto& production : rule.second) {
            bool contains_epsilon = false;
            for (const auto& token : production) {
                if (is_terminal(token)) {
                    p_parsing_table[non_terminal][token] = production;
                    break;
                } else {
                    for (const auto& first : p_first_set[token]) {
                        if (first != " ") {
                            p_parsing_table[non_terminal][first] = production;
                        } else {
                            contains_epsilon = true;
                        }
                    }
                    if (!contains_epsilon) break;
                }
            }
            if (contains_epsilon) {
                for (const auto& follow : p_follow_set[non_terminal]) {
                    p_parsing_table[non_terminal][follow] = production;
                }
            }
        }
    }
}

std::vector<std::string> GrammarTableBuilder::get_rule(const std::string& non_terminal, const std::string& terminal) const {
    auto it = p_parsing_table.find(non_terminal);
    if (it != p_parsing_table.end()) {
        auto jt = it->second.find(terminal);
        if (jt != it->second.end()) {
            return jt->second;
        }
    }
    return std::vector<std::string>();
}
