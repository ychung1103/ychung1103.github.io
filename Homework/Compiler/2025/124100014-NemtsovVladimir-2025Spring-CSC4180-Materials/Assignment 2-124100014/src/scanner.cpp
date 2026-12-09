#include <scanner.hpp>

DFA::~DFA() {
    for (auto state : states) {
        state->transition.clear();
        delete state;
    }
}

void DFA::print() {
    printf("DFA:\n");
    for (auto state : states)
        state->print();
}

/**
 * Epsilon NFA
 * (Start) -[EPSILON]-> (End)
 */
NFA::NFA() {
    start = new State();
    end = new State();
    start->transition[EPSILON] = {end};
}

/**
 * NFA for a single character
 * (Start) -[c]-> (End)
 * It acts as the unit of operations like union, concat, and kleene star
 * @param c: a single char for NFA
 * @return NFA with only one char
 */
NFA::NFA(char c) {
    start = new State();
    end = new State();
    start->transition[c] = {end};
}

NFA::~NFA() {
    for (auto state : iter_states()) {
        state->transition.clear();
        delete state;
    }
}

/**
 * Concat a string of char
 * Start from the NFA of the first char, then merge all following char NFAs
 * @param str: input string
 * @return
 */
NFA* NFA::from_string(std::string str) {
    if (str.empty()) return nullptr;

    auto nfa = new NFA(str[0]);
    for (size_t i = 1; i < str.size(); ++i) {
        auto next_nfa = new NFA(str[i]);
        nfa->concat(next_nfa);
    }
    return nfa;
}

/**
 * RegExp: [a-zA-Z]
 * @return
 */
NFA* NFA::from_letter() {
    auto nfa = new NFA();
    for (char c = 'a'; c <= 'z'; ++c) {
        auto letter_nfa = new NFA(c);
        nfa->set_union(letter_nfa);
    }
    for (char c = 'A'; c <= 'Z'; ++c) {
        auto letter_nfa = new NFA(c);
        nfa->set_union(letter_nfa);
    }
    return nfa;
}

/**
 * RegExp: [0-9]
 * @return
 */
NFA* NFA::from_digit() {
    auto nfa = new NFA();
    for (char c = '0'; c <= '9'; ++c) {
        auto digit_nfa = new NFA(c);
        nfa->set_union(digit_nfa);
    }
    return nfa;
}

/**
 * NFA for any char (ASCII 0-127)
 */
NFA* NFA::from_any_char() {
    auto nfa = new NFA();
    for (char c = 0; c <= 127; ++c) {
        auto char_nfa = new NFA(c);
        nfa->set_union(char_nfa);
    }
    return nfa;
}
/**
 * Concatanat two NFAs
 * @param from: NFA pointer to be concated after the current NFA
 * @return: this -> from
 */
void NFA::concat(NFA* from) {
    start->transition[EPSILON].insert(from->start);
    end->accepted = false;
    end = from->end;
    delete from;
}

/**
 * Set Union with another NFA
 * @param
 */
void NFA::set_union(NFA* from) {
    auto new_start = new State();
    new_start->transition[EPSILON] = {start, from->start};
    start = new_start;
    end->transition[EPSILON].clear();

    from->end->transition[EPSILON].clear();
    auto new_end = new State(); /* This causes a core dump */

    end->transition[EPSILON] = {new_end}; 
    from->end->transition[EPSILON] = {new_end};
    end->accepted = false;
    from->end->accepted = false;
    end = new_end;
    delete from;
}

/**
 * Set Union with a set of NFAs
 */
void NFA::set_union(std::set<NFA*> set) {
    for (auto nfa : set) {
        set_union(nfa);
    }
}

/**
 * Kleene Star Operation
 */
void NFA::kleene_star() {
    auto new_start = new State();
    auto new_end = new State();
    new_start->transition[EPSILON] = {start, new_end};
    end->transition[EPSILON] = {start, new_end};
    start = new_start;
    end = new_end;
}

/**
 * Determinize NFA to DFA by subset construction
 * @return DFA
 */
DFA* NFA::to_DFA() {
    auto dfa = new DFA();
    std::map<std::set<State*>, DFA::State*> state_map;
    std::queue<std::set<State*>> unprocessed_states;

    auto start_closure = epsilon_closure(start);
    if (start_closure.empty()) { // Handle empty start closure
        std::cerr << "Error: NFA start state has no epsilon closure." << std::endl;
        delete dfa;
        return nullptr;
    }

    auto dfa_start = new DFA::State();
    dfa->states.push_back(dfa_start);
    state_map[start_closure] = dfa_start;
    unprocessed_states.push(start_closure);

    while (!unprocessed_states.empty()) {
        auto current_closure = unprocessed_states.front();
        unprocessed_states.pop();
        auto current_dfa_state = state_map[current_closure];

        for (char c = 0; c <= 127; ++c) {
            auto move_closure = move(current_closure, c);
            if (move_closure.empty()) continue;

            auto epsilon_closure_result = epsilon_closure(move_closure);
            if (epsilon_closure_result.empty()) continue; // Skip empty closures

            if (state_map.find(epsilon_closure_result) == state_map.end()) {
                auto new_dfa_state = new DFA::State();
                dfa->states.push_back(new_dfa_state);
                state_map[epsilon_closure_result] = new_dfa_state;
                unprocessed_states.push(epsilon_closure_result);
            }
            current_dfa_state->transition[c] = state_map[epsilon_closure_result];
        }

        for (auto state : current_closure) {
            if (state->accepted) {
                current_dfa_state->accepted = true;
                current_dfa_state->token_class = state->token_class;
            }
        }
    }

    return dfa;
}

/**
 * Get the closure of the given Nstates set
 * It means all the Nstates can be reached with the given Nstates set without any actions
 * @param state: State* , the starting state of getting epsilon closure
 * @return {set<State&>} The closure of state
 */
std::set<NFA::State*> NFA::epsilon_closure(NFA::State* state) {
    return epsilon_closure(std::set<State*>{state});
}

std::set<NFA::State*> NFA::epsilon_closure(std::set<NFA::State*> states) {
    std::set<State*> closure = states;
    std::queue<State*> to_process;
    for (auto state : states) to_process.push(state);

    while (!to_process.empty()) {
        auto current = to_process.front();
        to_process.pop();
        for (auto neighbor : current->transition[EPSILON]) {
            if (closure.find(neighbor) == closure.end()) {
                closure.insert(neighbor);
                to_process.push(neighbor);
            }
        }
    }

    return closure;
}

/**
 * Get the set of neighbor states from the closure of starting state through char c
 * @param closure
 * @param c
 * @return
 */
std::set<NFA::State*> NFA::move(std::set<NFA::State*> closure, char c) {
    std::set<State*> result;
    for (auto state : closure) {
        if (state->transition.find(c) != state->transition.end()) {
            result.insert(state->transition[c].begin(), state->transition[c].end());
        }
    }
    return result;
}

void NFA::print() {
    printf("NFA:\n");
    for (auto state : iter_states())
        state->print();
}

/**
 * BFS Traversal
 */
std::vector<NFA::State*> NFA::iter_states() {
    std::vector<State*> states{};
    states.emplace_back(start);
    std::queue<State*> states_to_go{};
    states_to_go.emplace(start);
    std::set<State*> visited_states = {start};
    while(!states_to_go.empty()) {
        State* state = states_to_go.front();
        states_to_go.pop();
        for (auto trans : state->transition) {
            for (auto neighbor : trans.second) {
                if (visited_states.find(neighbor) == visited_states.end()) {
                    states_to_go.emplace(neighbor);
                    visited_states.insert(neighbor);
                    states.emplace_back(neighbor);
                }
            }
        }
    }
    return states;
}

/**
 * Constructor: Scanner
 * @usage: Scanner origin;
 *         Scanner scanner(reserved_word_strs, token_strs, reserced_word_num, token_num);
 * --------------------------------------------------------------------------------------
 * Create a Scanner object. The default constructor will not be used, and the second form
 * will create the NFA and DFA machines based on the given reserved words and tokens
 */
Scanner::Scanner() {
    nfa = new NFA();
    dfa = nullptr;
}

/**
 * Given a filename of a source program, print all the tokens of it
 * @param {string} filename
 * @return 0 for success, -1 for failure
 */ 
int Scanner::scan(std::string &filename) {
    if (dfa == nullptr || dfa->states.empty()) { // Ensure DFA is initialized and has states
        std::cerr << "DFA is not initialized or empty. Call NFA_to_DFA() first." << std::endl;
        return -1;
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return -1;
    }

    std::string line;
    while (std::getline(file, line)) {
        DFA::State* current_state = dfa->states[0];
        std::string token_buffer;

        for (char c : line) {
            if (current_state->transition.find(c) != current_state->transition.end()) {
                current_state = current_state->transition[c];
                token_buffer += c;

                if (current_state->accepted) {
                    std::cout << token_buffer
                              << "\t" << token_class_to_str(current_state->token_class)
                              << std::endl;
                    token_buffer.clear();
                    current_state = dfa->states[0];
                }
            } else {
                if (!token_buffer.empty()) {
                    std::cerr << "Unrecognized token: " << token_buffer << std::endl;
                    token_buffer.clear();
                }
                current_state = dfa->states[0];
            }
        }

        if (!token_buffer.empty() && current_state->accepted) {
            std::cout << "Token: " << token_buffer
                      << ", Class: " << token_class_to_str(current_state->token_class)
                      << std::endl;
        } else if (!token_buffer.empty()) {
            std::cerr << "Unrecognized token: " << token_buffer << std::endl;
        }
    }

    file.close();
    return 0;
}

/**
 * Add string tokens, usually for reserved words, punctuations, and operators
 * @param token_str: exact string to match for token recognition
 * @param token_class
 * @param precedence: precedence of token, especially for operators
 * @return
 */
void Scanner::add_token(std::string token_str, TokenClass token_class, unsigned int precedence) {
    auto keyword_nfa = NFA::from_string(token_str);
    printf("NFA from string was created\n");
    keyword_nfa->set_token_class_for_end_state(token_class, precedence);
    printf("Token class for end state was set\n");
    nfa->set_union(keyword_nfa);
    printf("NFA was united with new NFA\n");
}

/**
 * Token: ID (Identifier)
 * RegExp: [a-zA-Z][a-zA-Z0-9_]*
 * @param token_class
 * @param precedence
 * @return
 */
void Scanner::add_identifier_token(TokenClass token_class, unsigned int precedence) {
    auto letter_nfa = NFA::from_letter();
    auto letter_or_digit_nfa = NFA::from_letter();
    letter_or_digit_nfa->set_union(NFA::from_digit());
    letter_or_digit_nfa->set_union(new NFA('_'));
    letter_nfa->concat(letter_or_digit_nfa);
    letter_or_digit_nfa->kleene_star();
    letter_nfa->concat(letter_or_digit_nfa);
    letter_nfa->set_token_class_for_end_state(token_class, precedence);
    nfa->set_union(letter_nfa);
}

/**
 * Token: INTEGER
 * RegExp: [1-9][0-9]*
 * @param token_class
 * @param precedence
 * @return
 */
void Scanner::add_integer_token(TokenClass token_class, unsigned int precedence) {
    auto non_zero_digit_nfa = new NFA('1');
    for (char c = '2'; c <= '9'; ++c) {
        non_zero_digit_nfa->set_union(new NFA(c));
    }
    auto digit_nfa = NFA::from_digit();
    digit_nfa->kleene_star();
    non_zero_digit_nfa->concat(digit_nfa);
    non_zero_digit_nfa->set_token_class_for_end_state(token_class, precedence);
    nfa->set_union(non_zero_digit_nfa);
}

/**
 * Token Class: STRINGLITERAL
 * RegExp: "(.|")*"
 * @param token_class
 * @param precedence
 * @return
 */
void Scanner::add_string_token(TokenClass token_class, unsigned int precedence) {
    auto quote_nfa = new NFA('"');
    auto any_char_nfa = NFA::from_any_char();
    auto escaped_quote_nfa = new NFA('"');
    any_char_nfa->set_union(escaped_quote_nfa);
    any_char_nfa->kleene_star();
    quote_nfa->concat(any_char_nfa);
    quote_nfa->concat(new NFA('"'));
    quote_nfa->set_token_class_for_end_state(token_class, precedence);
    nfa->set_union(quote_nfa);
}

/**
 * Token Class: COMMENT
 * RegExp: //.*
 * @param token_class
 * @param precedence
 * @return
 */
void Scanner::add_comment_token(TokenClass token_class, unsigned int precedence) {
    auto slash_nfa = new NFA('/');
    slash_nfa->concat(new NFA('/'));
    auto any_char_nfa = NFA::from_any_char();
    any_char_nfa->kleene_star();
    slash_nfa->concat(any_char_nfa);
    slash_nfa->set_token_class_for_end_state(token_class, precedence);
    nfa->set_union(slash_nfa);
}
