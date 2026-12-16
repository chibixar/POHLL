#pragma once

#include <iostream>
#include <iomanip>
#include <string>

template <typename T>
class BinaryTree        // Шаблоннае бінарнае дрэва пошуку для доступу па ключы.
{
private:
    struct Node         // Унутраная структура вузла дрэва.
    {
        T data;         // Даныя вузла.
        Node* left;     // Указальнік на левае паддрэва.
        Node* right;    // Указальнік на правае паддрэва.

        explicit Node(const T& value);  // Ініцыялізацыя вузла з зададзеным значэннем.
    };

    Node* root = nullptr;   // Корань бінарнага дрэва.
    int count = 0;          // Агульная колькасць вузлоў у дрэве.

    Node* copyNode(const Node* node);                                           // Рэкурсіўнае глыбокае капіраванне паддрэва.
    void clearNode(Node* node);                                                 // Рэкурсіўнае выдаленне ўсіх вузлоў паддрэва.
    Node* insertNode(Node* node, const T& value, bool& added);                  // Рэкурсіўная ўстаўка ключа ў паддрэва.
    Node* findMin(Node* node) const;                                            // Пошук вузла з найменшым ключом у паддрэве.
    Node* removeNode(Node* node, const T& value, bool& removed);                // Рэкурсіўнае выдаленне вузла па ключы.
    const Node* findNode(const Node* node, const T& value) const;               // Рэкурсіўны пошук вузла па значэнні.
    void printSideways(const Node* node, int level, std::ostream& os) const;    // Гарызантальны вывад структуры дрэва.
    void printInOrder(const Node* node, std::ostream& os) const;                // Сіметрычны абыход для вываду па ўзрастанні.

public:
    BinaryTree();                           // Канструктар пустога дрэва.
    BinaryTree(const BinaryTree& other);    // Канструктар глыбокага капіравання дрэва.
    ~BinaryTree();                          // Дэструктар з вызваленнем усіх вузлоў.

    BinaryTree& operator=(const BinaryTree& other);     // Аператар глыбокага прысвойвання дрэва.

    bool add(const T& value);                               // Даданне ўнікальнага значэння ў дрэва.
    bool remove(const T& value);                            // Выдаленне значэння з дрэва.
    const T* find(const T& value) const;                    // Пошук значэння з вяртаннем указальніка.
    void print(std::ostream& os = std::cout) const;         // Вывад структуры дрэва ў паток.
    void printList(std::ostream& os = std::cout) const;     // Вывад элементаў у адсартаваным парадку.
    void clear();                                           // Поўная ачыстка дрэва.

    int size() const;       // Вяртанне колькасці вузлоў у дрэве.
    bool isEmpty() const;   // Праверка дрэва на пустату.
};

#include "tree.tpp"
