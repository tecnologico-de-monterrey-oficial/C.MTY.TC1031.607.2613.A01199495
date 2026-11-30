#ifndef EVIDENCE3_BST_H
#define EVIDENCE3_BST_H

#include <cstddef>
#include <functional>
#include <vector>

template <typename T, typename Compare = std::less<T>>
class BST {
private:
    struct Node {
        T key;
        std::size_t count = 1;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(const T& value) : key(value) {}
    };
    Node* root = nullptr;
    std::size_t nodes = 0;
    int levels = 0;
    Compare compare;

public:
    struct SearchResult {
        std::size_t count = 0;
        std::size_t comparisons = 0;
    };

    explicit BST(Compare comparator = Compare()) : compare(comparator) {}
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    ~BST() { clear(); }

    void clear() {
        while (root != nullptr) {
            if (root->left != nullptr) {
                Node* child = root->left;
                root->left = child->right;
                child->right = root;
                root = child;
            } else {
                Node* oldRoot = root;
                root = root->right;
                delete oldRoot;
            }
        }
        nodes = 0;
        levels = 0;
    }

    // IA (resumen): "Adaptar el BST para contar IPs". Aceptada: un contador registra las repetidas sin crear otro nodo.
    void insert(const T& value) {
        Node** link = &root;
        int depth = 1;
        while (*link != nullptr) {
            Node* current = *link;
            if (compare(value, current->key)) link = &current->left;
            else if (compare(current->key, value)) link = &current->right;
            else {
                ++current->count;
                return;
            }
            ++depth;
        }
        *link = new Node(value);
        ++nodes;
        if (depth > levels) levels = depth;
    }

    SearchResult search(const T& value) const {
        SearchResult result;
        const Node* current = root;
        while (current != nullptr) {
            ++result.comparisons;
            if (compare(value, current->key)) current = current->left;
            else {
                ++result.comparisons;
                if (compare(current->key, value)) current = current->right;
                else {
                    result.count = current->count;
                    return result;
                }
            }
        }
        return result;
    }

    std::size_t size() const { return nodes; }
    bool empty() const { return root == nullptr; }
    int height() const { return levels; }

    template <typename Visitor>
    void inorder(Visitor visit) const {
        std::vector<const Node*> pending;
        const Node* current = root;
        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            }
            current = pending.back();
            pending.pop_back();
            visit(current->key, current->count);
            current = current->right;
        }
    }
};

#endif
