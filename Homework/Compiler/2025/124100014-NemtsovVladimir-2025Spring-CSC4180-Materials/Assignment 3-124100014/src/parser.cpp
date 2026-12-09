#include <parser.hpp>

void Parser::parse(const std::vector<std::string>& input) {

    p_stack.push("$");
    p_stack.push("prog");

    p_syntax_tree = std::make_shared<Tree>("prog"); // Initialize syntax tree with start symbol
    auto current_node = p_syntax_tree;

    size_t input_index = 0;

    while (!p_stack.empty()) {
        std::string top = p_stack.top();
        p_stack.pop();

        if (input_index >= input.size()) {
            throw std::runtime_error("Unexpected end of input");
        }

        const std::string& current_token = input[input_index];

        if (top == "$") {
            if (current_token == "$") {
                break; // Successfully parsed
            } else {
                throw std::runtime_error("Input not fully consumed");
            }
        } else if (p_parse_table.is_terminal(top)) {
            if (top == current_token) {
                input_index++; // Match terminal
                current_node->set_value(current_token);
                current_node = current_node->get_parent();
            } else {
                throw std::runtime_error("Syntax error: unexpected token " + current_token);
            }
        } else {
            auto production = p_parse_table.get_rule(top, current_token);
            if (production.empty()) {
                throw std::runtime_error("Syntax error: no rule for " + top + " with token " + current_token);
            }

            for (auto it = production.rbegin(); it != production.rend(); ++it) {
                if (*it != "''") { // Ignore epsilon (empty production)
                    p_stack.push(*it);
                    auto child = std::make_shared<Tree>(*it);
                    current_node->add_child(child);
                }
            }

            current_node = current_node->get_last_child();
        }
    }

    if (input_index != input.size()) {
        throw std::runtime_error("Input not fully consumed");
    }
}