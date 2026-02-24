#include <string>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <chrono>


struct Node {
    int start = 0;
    int* end = 0;
    Node* suffix_link = nullptr;
    std::unordered_map<char, Node*> children;
    int leaf_index = 0;

    Node(int s = 0, int* e = 0) : start(s), end(e) {}
};

class Tree {
private:
    std::string text;
    Node* root;
    Node* active_node;
    int active_edge = 0;
    int active_length = 0;

    int remaining = 0;
    Node* last_created = nullptr;
    int global_end = 0;
    int leaf_counter = 1;

    void process_text() {
        for (size_t i = 0; i < text.size(); i++) {
            global_end = i;
            remaining++;
            last_created = nullptr;

            while (remaining > 0) {
                if (active_length == 0) {
                    active_edge = i;
                }

                auto child = active_node->children.find(text[active_edge]);
                if (child == active_node->children.end()) {
                    Node* new_leaf = new Node(i, &global_end);
                    new_leaf->leaf_index = leaf_counter++;
                    active_node->children[text[active_edge]] = new_leaf;
                    
                    if (last_created != nullptr) {
                        last_created->suffix_link = active_node;
                    }
                    last_created = active_node;
                } else {
                    Node* next_node = child->second;
                    int edge_length = get_edge_length(next_node);

                    if (active_length >= edge_length) {
                        active_edge += edge_length;
                        active_length -= edge_length;
                        active_node = next_node;
                        continue;
                    }

                    if (text[next_node->start + active_length] == text[i]) {
                        active_length++;
                        if (last_created != nullptr) {
                            last_created->suffix_link = active_node;
                        }
                        last_created = active_node;
                        break;
                    }

                    int* split_end = new int(next_node->start + active_length - 1);
                    Node* internal = new Node(next_node->start, split_end);
                    next_node->start += active_length;
                    
                    internal->children[text[next_node->start]] = next_node;
                    
                    Node* new_leaf = new Node(i, &global_end);
                    new_leaf->leaf_index = leaf_counter++;
                    internal->children[text[i]] = new_leaf;
                    
                    active_node->children[text[internal->start]] = internal;

                    if (last_created != nullptr) {
                        last_created->suffix_link = internal;
                    }
                    last_created = internal;
                }

                remaining--;
                if (active_node == root && active_length > 0) {
                    active_length--;
                    active_edge = i - remaining + 1;
                } else if (active_node != root) {
                    active_node = active_node->suffix_link ? active_node->suffix_link : root;
                }
            }
        }
    }

    int get_edge_length(Node* node) {
        return *(node->end) - node->start + 1;
    }

    void delete_tree(Node* node) {
        if (!node) return;
        for(auto [ch, child] : node->children) {
            delete_tree(child);
        }
        if (node->end != &global_end) {
            delete node->end;
        }
        delete node;
    }

    void collect_leaf_indices(Node* node, std::vector<int>& indices) {
        if (node->children.empty()) {
            indices.push_back(node->leaf_index);
            return;
        }
        for (auto& [ch, child] : node->children) {
            collect_leaf_indices(child, indices);
        }
    }

public:
    Tree(const std::string& input_text) {
        text = input_text + "$";
        root = new Node();
        active_node = root;
        global_end = -1;
        process_text();
    }

    std::vector<int> find(const std::string& pattern) {
        std::vector<int> positions;
        Node* current = root;
        int pattern_index = 0;
        
        while (pattern_index < pattern.size()) {
            char current_char = pattern[pattern_index];
            
            auto it = current->children.find(current_char);
            if (it == current->children.end()) {
                return positions;
            }

            Node* child = it->second;
            int edge_start = child->start;
            int edge_end = *(child->end);
            int edge_length = edge_end - edge_start + 1;

            for (int i = 0; i < edge_length && pattern_index < pattern.size(); ++i) {
                if (pattern[pattern_index] != text[edge_start + i]) {
                    return positions;
                }
                pattern_index++;
            }
            
            if (pattern_index == pattern.size()) {
                collect_leaf_indices(child, positions);
                return positions;
            }
            current = child;
        }
        return positions;
    }

    void print_tree(Node* node = nullptr, int depth = 0) {
        if (node == nullptr) node = root;
        
        for (int i = 0; i < depth; i++) std::cout << "  ";
        
        if (node == root) {
            std::cout << "Root";
        } else {
            std::cout << text.substr(node->start, *(node->end) - node->start + 1);
            if (node->children.empty()) std::cout << " [" << node->leaf_index << "]";
        }
        
        if (node->suffix_link) std::cout << " -> " << text.substr(node->suffix_link->start, 2);
        std::cout << std::endl;
        
        for (auto& [ch, child] : node->children) {
            print_tree(child, depth + 1);
        }
    }

    ~Tree() {
        delete_tree(root);
    }
};

int main() {
    std::string text;
    std::getline(std::cin, text);
    auto start = std::chrono::steady_clock::now();
    Tree tree(text);
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Program took " << duration.count() << " milliseconds to execute" << std::endl;
    
    std::string pattern;
    int counter = 1;
    
    while (std::getline(std::cin, pattern)) {
        if (pattern.empty()) {
            counter++;
            continue;
        }
        
        std::vector<int> result = tree.find(pattern);
        std::sort(result.begin(), result.end());
        
        if (!result.empty()) {
            std::cout << counter << ": ";
            for (size_t i = 0; i < result.size(); i++) {
                std::cout << result[i];
                if (i != result.size() - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        counter++;
    }
    return 0;
}