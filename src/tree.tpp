#pragma once

template <typename T>
BinaryTree<T>::Node::Node(const T& value)
    : data(value), left(nullptr), right(nullptr) {}     // Ініцыялізацыя новага ліставога вузла.

template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::copyNode(const Node* node)
{
    if (!node) return nullptr;
    Node* fresh = new Node(node->data);     // Стварэнне копіі бягучага вузла.
    fresh->left = copyNode(node->left);     // Рэкурсіўнае капіраванне левага паддрэва.
    fresh->right = copyNode(node->right);   // Рэкурсіўнае капіраванне правага паддрэва.
    return fresh;
}

template <typename T>
void BinaryTree<T>::clearNode(Node* node)
{
    if (node)
    {
        clearNode(node->left);      // Рэкурсіўная ачыстка левага паддрэва.
        clearNode(node->right);     // Рэкурсіўная ачыстка правага паддрэва.
        delete node;                // Вызваленне памяці бягучага вузла.
    }
}

template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::insertNode(Node* node, const T& value, bool& added)
{
    if (!node)
    {
        added = true;
        return new Node(value);                                 // Стварэнне новага вузла ў пустой пазіцыі.
    }
    if (value < node->data)
    {
        node->left = insertNode(node->left, value, added);      // Пошук месца ўстаўкі ў левым паддрэве.
    }
    else if (node->data < value)
    {
        node->right = insertNode(node->right, value, added);    // Пошук месца ўстаўкі ў правым паддрэве.
    }
    else
    {
        added = false;                                          // Дублікат ключа не дадаецца паўторна.
    }
    return node;
}

template <typename T>
typename BinaryTree<T>::Node* BinaryTree<T>::findMin(Node* node) const
{
    while (node && node->left)
        node = node->left;  // Спуск па левай галіне да мінімальнага ключа.
    return node;
}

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
        node->left = removeNode(node->left, value, removed);    // Працяг пошуку выдаляемага вузла злева.
    }
    else if (node->data < value)
    {
        node->right = removeNode(node->right, value, removed);  // Працяг пошуку выдаляемага вузла справа.
    }
    else
    {
        removed = true;
        if (!node->left)                                        // Выпадак адсутнасці левага паддрэва.
        {
            Node* rightChild = node->right;
            delete node;
            return rightChild;
        }
        if (!node->right)                                       // Выпадак адсутнасці правага паддрэва.
        {
            Node* leftChild = node->left;
            delete node;
            return leftChild;
        }

        Node* successor = findMin(node->right);                             // Пошук найменшага пераемніка справа.
        node->data = successor->data;                                       // Замена даных выдаляемага вузла.
        node->right = removeNode(node->right, successor->data, removed);    // Выдаленне пераемніка з правага паддрэва.
    }
    return node;
}

template <typename T>
const typename BinaryTree<T>::Node* BinaryTree<T>::findNode(const Node* node, const T& value) const
{
    if (!node) return nullptr;
    if (value < node->data) return findNode(node->left, value);     // Пошук ключа ў левым паддрэве.
    if (node->data < value) return findNode(node->right, value);    // Пошук ключа ў правым паддрэве.
    return node;
}

template <typename T>
void BinaryTree<T>::printSideways(const Node* node, int level, std::ostream& os) const
{
    if (!node) return;
    printSideways(node->right, level + 1, os);                          // Спачатку вывад правай галіны дрэва.
    os << std::string(level * 6, ' ') << "--> " << node->data << "\n";  // Вывад вузла з водступам па ўзроўні.
    printSideways(node->left, level + 1, os);                           // Затым вывад левай галіны дрэва.
}

template <typename T>
void BinaryTree<T>::printInOrder(const Node* node, std::ostream& os) const
{
    if (!node) return;
    printInOrder(node->left, os);   // Сіметрычны абыход левага паддрэва.
    os << node->data << " ";        // Вывад бягучага элемента па ўзрастанні.
    printInOrder(node->right, os);  // Сіметрычны абыход правага паддрэва.
}

template <typename T>
BinaryTree<T>::BinaryTree() : root(nullptr), count(0) {}    // Ініцыялізацыя пустога дрэва.

template <typename T>
BinaryTree<T>::BinaryTree(const BinaryTree& other)
    : root(copyNode(other.root)), count(other.count) {}     // Глыбокае капіраванне дрэва.

template <typename T>
BinaryTree<T>::~BinaryTree()
{
    clear();    // Вызваленне ўсіх вузлоў пры знішчэнні дрэва.
}

template <typename T>
BinaryTree<T>& BinaryTree<T>::operator=(const BinaryTree& other)
{
    if (this != &other)
    {
        clear();    // Ачыстка бягучага дрэва перад капіраваннем.
        root = copyNode(other.root);
        count = other.count;
    }
    return *this;
}

template <typename T>
bool BinaryTree<T>::add(const T& value)
{
    bool added = false;
    root = insertNode(root, value, added);  // Устаўка значэння пачынаючы ад кораня.
    if (added) ++count;
    return added;
}

template <typename T>
bool BinaryTree<T>::remove(const T& value)
{
    bool removed = false;
    root = removeNode(root, value, removed);    // Выдаленне вузла пачынаючы ад кораня.
    if (removed) --count;
    return removed;
}

template <typename T>
const T* BinaryTree<T>::find(const T& value) const
{
    const Node* node = findNode(root, value);   // Пошук вузла ў дрэве ад кораня.
    return node ? &(node->data) : nullptr;
}

template <typename T>
void BinaryTree<T>::print(std::ostream& os) const
{
    if (!root)
    {
        os << "(Empty Tree)\n";     // Паведамленне для пустога дрэва.
        return;
    }
    printSideways(root, 0, os);     // Гарызантальны вывад ад кораня.
}

template <typename T>
void BinaryTree<T>::printList(std::ostream& os) const
{
    printInOrder(root, os);     // Вывад усіх элементаў па ўзрастанні.
    os << "\n";
}

template <typename T>
void BinaryTree<T>::clear()
{
    clearNode(root);    // Выдаленне ўсіх вузлоў дрэва.
    root = nullptr;
    count = 0;
}

template <typename T>
int BinaryTree<T>::size() const
{
    return count;   // Вяртанне колькасці вузлоў у дрэве.
}

template <typename T>
bool BinaryTree<T>::isEmpty() const
{
    return count == 0;  // Праверка адсутнасці вузлоў у дрэве.
}
