#pragma once

template <typename T>
BinaryTree<T>::Node::Node(const T& value)
    : data(value), left(nullptr), right(nullptr) {}

// Рэкурсіўнае глыбокае капіраванне паддрэва.
template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::copyNode(const Node* node)
{
    if (!node) return nullptr;
    Node* fresh = new Node(node->data);
    fresh->left = copyNode(node->left);
    fresh->right = copyNode(node->right);
    return fresh;
}

// Рэкурсіўнае вызваленне памяці ўсіх вузлоў паддрэва.
template <typename T>
void BinaryTree<T>::clearNode(Node* node)
{
    if (node)
    {
        clearNode(node->left);
        clearNode(node->right);
        delete node;
    }
}

// Рэкурсіўная ўстаўка новага ключа з захаваннем уласцівасці ўпарадкаванасці.
template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::insertNode(Node* node, const T& value, bool& added)
{
    if (!node)
    {
        added = true;
        return new Node(value);
    }
    if (value < node->data)
    {
        node->left = insertNode(node->left, value, added);
    }
    else if (node->data < value)
    {
        node->right = insertNode(node->right, value, added);
    }
    else
    {
        added = false; // Дублікат ключа не дадаецца паўторна.
    }
    return node;
}

// Пошук вузла з найменшым ключом у левай галіне паддрэва.
template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::findMin(Node* node) const
{
    while (node && node->left)
        node = node->left;
    return node;
}

// Рэкурсіўнае выдаленне вузла па ключы з апрацоўкай трох выпадкаў нашчадкаў.
template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::removeNode(Node* node, const T& value, bool& removed)
{
    if (!node)
    {
        removed = false;
        return nullptr;
    }

    if (value < node->data)
    {
        node->left = removeNode(node->left, value, removed);
    }
    else if (node->data < value)
    {
        node->right = removeNode(node->right, value, removed);
    }
    else
    {
        removed = true;
        // Выпадак адсутнасці левага або правага паддрэва.
        if (!node->left)
        {
            Node* rightChild = node->right;
            delete node;
            return rightChild;
        }
        if (!node->right)
        {
            Node* leftChild = node->left;
            delete node;
            return leftChild;
        }

        // Замена выдаляемага вузла найменшым элементам правага паддрэва.
        Node* successor = findMin(node->right);
        node->data = successor->data;
        node->right = removeNode(node->right, successor->data, removed);
    }
    return node;
}

// Рэкурсіўны бінарны пошук вузла па зададзеным значэнні.
template <typename T>
const typename BinaryTree<T>::Node* BinaryTree<T>::findNode(const Node* node, const T& value) const
{
    if (!node) return nullptr;
    if (value < node->data) return findNode(node->left, value);
    if (node->data < value) return findNode(node->right, value);
    return node;
}

// Гарызантальны іерархічны вывад структуры дрэва з водступамі па ўзроўнях.
template <typename T>
void BinaryTree<T>::printSideways(const Node* node, int level, std::ostream& os) const
{
    if (!node) return;
    printSideways(node->right, level + 1, os);
    os << std::string(level * 6, ' ') << "--> " << node->data << "\n";
    printSideways(node->left, level + 1, os);
}

// Сіметрычны абыход дрэва для вываду элементаў па ўзрастанні ключоў.
template <typename T>
void BinaryTree<T>::printInOrder(const Node* node, std::ostream& os) const
{
    if (!node) return;
    printInOrder(node->left, os);
    os << node->data << " ";
    printInOrder(node->right, os);
}

template <typename T>
BinaryTree<T>::BinaryTree() : root(nullptr), count(0) {}

template <typename T>
BinaryTree<T>::BinaryTree(const BinaryTree& other)
    : root(copyNode(other.root)), count(other.count) {}

template <typename T>
BinaryTree<T>::~BinaryTree()
{
    clear();
}

template <typename T>
BinaryTree<T>& BinaryTree<T>::operator=(const BinaryTree& other)
{
    if (this != &other)
    {
        clear();
        root = copyNode(other.root);
        count = other.count;
    }
    return *this;
}

template <typename T>
bool BinaryTree<T>::add(const T& value)
{
    bool added = false;
    root = insertNode(root, value, added);
    if (added) ++count;
    return added;
}

template <typename T>
bool BinaryTree<T>::remove(const T& value)
{
    bool removed = false;
    root = removeNode(root, value, removed);
    if (removed) --count;
    return removed;
}

template <typename T>
const T* BinaryTree<T>::find(const T& value) const
{
    const Node* node = findNode(root, value);
    return node ? &(node->data) : nullptr;
}

template <typename T>
void BinaryTree<T>::print(std::ostream& os) const
{
    if (!root)
    {
        os << "(Empty Tree)\n";
        return;
    }
    printSideways(root, 0, os);
}

template <typename T>
void BinaryTree<T>::printList(std::ostream& os) const
{
    printInOrder(root, os);
    os << "\n";
}

template <typename T>
void BinaryTree<T>::clear()
{
    clearNode(root);
    root = nullptr;
    count = 0;
}

template <typename T>
int BinaryTree<T>::size() const
{
    return count;
}

template <typename T>
bool BinaryTree<T>::isEmpty() const
{
    return count == 0;
}
