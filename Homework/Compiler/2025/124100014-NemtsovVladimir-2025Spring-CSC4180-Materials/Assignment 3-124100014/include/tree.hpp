#ifndef TREE_HPP
#define TREE_HPP

#include <memory>
#include <vector>

struct Tree {
public:
    Tree(std::string token): p_value(token), is_terminal(false), p_children(), p_parent() {}
    void add_child(std::shared_ptr<Tree> child) {
        p_children.push_back(child);
        child->set_parent(std::make_shared<Tree>(*this));
    }
    void set_parent(std::shared_ptr<Tree> parent) {
        p_parent = parent;
    }
    void set_terminal(bool terminal) {
        is_terminal = terminal;
    }
    bool is_terminal_node() const {
        return is_terminal;
    }
    const std::string& get_value() const {
        return p_value;
    }
    const std::vector<std::shared_ptr<Tree>>& get_children() const {
        return p_children;
    }
    std::shared_ptr<Tree> get_last_child() const {
        return p_children.empty() ? nullptr : p_children.back();
    }
    void set_value(const std::string& value) {
        p_value = value;
    }
    std::shared_ptr<Tree> get_parent() const {
        return p_parent;
    }

    void print_tree(int depth = 0) const {
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";
        }
        std::cout << p_value << (is_terminal ? " (terminal)" : "") << std::endl;
        for (const auto& child : p_children) {
            child->print_tree(depth + 1);
        }
    }

private:
    std::string p_value;
    bool is_terminal;
    std::vector<std::shared_ptr<Tree>> p_children;
    std::shared_ptr<Tree> p_parent;
};

#endif // TREE_HPP