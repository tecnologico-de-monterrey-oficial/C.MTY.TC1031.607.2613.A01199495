#ifndef TREENODE_H
#define TREENODE_H

#include <cstddef>

template<typename T>
struct TreeNode {
    T data;
    std::size_t count;
    TreeNode<T>* left;
    TreeNode<T>* right;

    TreeNode(const T& value) : data(value), count(1), left(nullptr), right(nullptr) {}
};

#endif
