#pragma once

#include <iostream>
#include <iomanip>
#include <string>

// Шаблоннае бінарнае дрэва пошуку для хуткага доступу да элементаў па ключы.
template <typename T>
class BinaryTree
{
private:
    // Унутраная структура вузла дрэва.
    struct Node
    {
        T data;      // Даныя вузла.
        Node* left;  // Указальнік на левае паддрэва.
        Node* right; // Указальнік на правае паддрэва.

        explicit Node(const T& value);
    };

    Node* root = nullptr; // Корань бінарнага дрэва.
    int count = 0;        // Агульная колькасць вузлоў у дрэве.

    // Рэкурсіўныя дапаможныя метады працы з паддрэвамі.
    Node* copyNode(const Node* node);
    void clearNode(Node* node);
    Node* insertNode(Node* node, const T& value, bool& added);
    Node* findMin(Node* node) const;
    Node* removeNode(Node* node, const T& value, bool& removed);
    const Node* findNode(const Node* node, const T& value) const;
    void printSideways(const Node* node, int level, std::ostream& os) const;
    void printInOrder(const Node* node, std::ostream& os) const;

public:
    BinaryTree();
    BinaryTree(const BinaryTree& other);
    ~BinaryTree();

    BinaryTree& operator=(const BinaryTree& other);

    bool add(const T& value);
    bool remove(const T& value);
    const T* find(const T& value) const;
    void print(std::ostream& os = std::cout) const;
    void printList(std::ostream& os = std::cout) const;
    void clear();

    int size() const;
    bool isEmpty() const;
};

#include "tree.tpp"
