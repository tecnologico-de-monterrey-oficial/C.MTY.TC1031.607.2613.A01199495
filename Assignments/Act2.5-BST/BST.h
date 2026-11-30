#ifndef BST_H
#define BST_H

#include "TreeNode.h"
#include <iostream>
#include <algorithm>
#include <cstddef>
#include "../Act2.3-Queue/Queue.h"

template<typename T>
class BST {
private:
    TreeNode<T>* root;
    std::size_t nodes = 0;

    void clear(TreeNode<T>* aux) {
        if (aux == nullptr) return;
        clear(aux->left);
        clear(aux->right);
        delete aux;
    }

    void inorder(TreeNode<T>* aux) const {
        if (aux == nullptr) return;
        inorder(aux->left);
        std::cout << aux->data << " ";
        inorder(aux->right);
    }

    template <typename Visitor>
    void inorderVisit(const TreeNode<T>* aux, Visitor& visit) const {
        if (aux == nullptr) return;
        inorderVisit(aux->left, visit);
        visit(aux->data, aux->count);
        inorderVisit(aux->right, visit);
    }

    void preorder(TreeNode<T>* aux) const {
        if (aux == nullptr) return;
        std::cout << aux->data << " ";
        preorder(aux->left);
        preorder(aux->right);
    }

    void postorder(TreeNode<T>* aux) const {
        if (aux == nullptr) return;
        postorder(aux->left);
        postorder(aux->right);
        std::cout << aux->data << " ";
    }

    int getHeight(TreeNode<T>* aux) const {
        if (aux == nullptr) return 0;
        return 1 + std::max(getHeight(aux->left), getHeight(aux->right));
    }

public:
    struct SearchResult {
        std::size_t count = 0;
        std::size_t comparisons = 0;
    };

    BST() : root(nullptr) {}
    ~BST() { clear(root); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    // IA (resumen): "Reutilizar mi BST para contar IPs". Modificada: conserve sus funciones y agregue un contador por llave.
    void insert(const T& value) {
        if (root == nullptr) {
            root = new TreeNode<T>(value);
            ++nodes;
            return;
        }
        TreeNode<T>* aux = root;
        while (true) {
            if (value == aux->data) {
                ++aux->count;
                return;
            }
            if (value < aux->data) {
                if (aux->left == nullptr) {
                    aux->left = new TreeNode<T>(value);
                    ++nodes;
                    return;
                }
                aux = aux->left;
            } else {
                if (aux->right == nullptr) {
                    aux->right = new TreeNode<T>(value);
                    ++nodes;
                    return;
                }
                aux = aux->right;
            }
        }
    }

    SearchResult search(const T& value) const {
        SearchResult result;
        TreeNode<T>* aux = root;
        while (aux != nullptr) {
            ++result.comparisons;
            if (value < aux->data) aux = aux->left;
            else {
                ++result.comparisons;
                if (aux->data < value) aux = aux->right;
                else {
                    result.count = aux->count;
                    return result;
                }
            }
        }
        return result;
    }

    bool find(const T& value) const { return search(value).count > 0; }
    std::size_t size() const { return nodes; }
    bool empty() const { return root == nullptr; }

    void clear() {
        clear(root);
        root = nullptr;
        nodes = 0;
    }

    template <typename Visitor>
    void inorder(Visitor visit) const { inorderVisit(root, visit); }

    void remove(const T& value) {
        TreeNode<T>* aux = root;
        TreeNode<T>* padre = nullptr;
        while (aux != nullptr && aux->data != value) {
            padre = aux;
            if (value < aux->data) aux = aux->left;
            else aux = aux->right;
        }
        if (aux == nullptr) return;

        if (aux->left != nullptr && aux->right != nullptr) {
            TreeNode<T>* sucesorPadre = aux;
            TreeNode<T>* sucesor = aux->right;
            while (sucesor->left != nullptr) {
                sucesorPadre = sucesor;
                sucesor = sucesor->left;
            }
            aux->data = sucesor->data;
            aux->count = sucesor->count;
            padre = sucesorPadre;
            aux = sucesor;
        }

        TreeNode<T>* hijo = (aux->left != nullptr) ? aux->left : aux->right;
        if (padre == nullptr) root = hijo;
        else if (padre->left == aux) padre->left = hijo;
        else padre->right = hijo;
        delete aux;
        --nodes;
    }

    void print() const { visit(2); }

    void visit(int tipo) const {
        if (root == nullptr) {
            std::cout << "El arbol esta vacio\n";
            return;
        }
        if (tipo == 1) preorder(root);
        else if (tipo == 2) inorder(root);
        else if (tipo == 3) postorder(root);
        else if (tipo == 4) {
            Queue<TreeNode<T>*> fila;
            fila.push(root);
            while (fila.getSize() > 0) {
                TreeNode<T>* aux = fila.pop();
                std::cout << aux->data << " ";
                if (aux->left != nullptr) fila.push(aux->left);
                if (aux->right != nullptr) fila.push(aux->right);
            }
        } else {
            std::cout << "Opcion invalida";
        }
        std::cout << "\n";
    }

    int height() const { return getHeight(root); }

    void ancestors(const T& value) const {
        if (!find(value)) {
            std::cout << "No se encontro el valor\n";
            return;
        }
        TreeNode<T>* aux = root;
        while (aux != nullptr && aux->data != value) {
            std::cout << aux->data << " ";
            if (value < aux->data) aux = aux->left;
            else aux = aux->right;
        }
        std::cout << "\n";
    }

    int whatLevelAmI(const T& value) const {
        TreeNode<T>* aux = root;
        int nivel = 1;
        while (aux != nullptr) {
            if (aux->data == value) return nivel;
            if (value < aux->data) aux = aux->left;
            else aux = aux->right;
            nivel++;
        }
        return -1;
    }
};

#endif
