#pragma once

#include <iostream>
#include <iomanip>
#include <string>

// Шаблоннае бінарнае дрэва пошуку для хуткага пошуку элементаў
template <typename T>
class BinaryTree
{
private:
    struct Node
    {
        T data;      // Даныя вузла
        Node* left;  // Левае паддрэва
        Node* right; // Правае паддрэва

        explicit Node(const T& value);
    };

    Node* root = nullptr; // Корань дрэва
    int count = 0;        // Колькасць вузлоў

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
