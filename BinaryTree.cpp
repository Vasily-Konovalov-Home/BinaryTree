// BinaryTree.cpp
#include "BinaryTree.h"
#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <stdexcept>

using namespace std;

// === КОНСТРУКТОРЫ И ДЕСТРУКТОР ===

// Конструктор по умолчанию
BinaryTree::BinaryTree() : root(nullptr), size(0) {
    cout << "Создано пустое дерево" << endl;
}

// Конструктор копирования
BinaryTree::BinaryTree(const BinaryTree& other)
    : root(copyTree(other.root)), size(other.size) {
    cout << "Вызван конструктор копирования" << endl;
}

// Деструктор
BinaryTree::~BinaryTree() {
    cout << "Вызван деструктор" << endl;
    clearTree(root);
}

// === ВСПОМОГАТЕЛЬНЫЕ ПРИВАТНЫЕ МЕТОДЫ ===

// Рекурсивное копирование дерева
BinaryTree::Node* BinaryTree::copyTree(Node* node) {
    if (!node) return nullptr;

    Node* newNode = new Node(node->data);
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);

    return newNode;
}

// Рекурсивная очистка памяти
void BinaryTree::clearTree(Node* node) {
    if (!node) return;

    clearTree(node->left);
    clearTree(node->right);

    cout << "Удален узел со значением: " << node->data << endl;
    delete node;
}

// === ОПЕРАТОРЫ ПРИСВАИВАНИЯ ===

// Оператор присваивания
BinaryTree& BinaryTree::operator=(const BinaryTree& other) {
    cout << "Вызван оператор присваивания" << endl;

    // Проверка на самоприсваивание
    if (this == &other) {
        return *this;
    }

    // Очищаем текущее дерево
    clearTree(root);
    root = nullptr;
    size = 0;

    // Копируем данные из другого дерева
    root = copyTree(other.root);
    size = other.size;

    return *this;
}

// === ОСНОВНЫЕ ОПЕРАЦИИ С ДЕРЕВОМ ===

// Вставка нового элемента в дерево
bool BinaryTree::insert(int value) {
    cout << "Попытка вставить: " << value << endl;

    // Создаем новый узел
    Node* newNode = new Node(value);

    // Случай 1: Дерево пустое
    if (!root) {
        root = newNode;
        size = 1;
        cout << "Вставлен корень: " << value << endl;
        return true;
    }

    // Случай 2: Дерево не пустое, ищем место для вставки
    Node* current = root;
    Node* parent = nullptr;

    // Спускаемся по дереву
    while (current) {
        parent = current;

        if (value < current->data) {
            current = current->left;
        } else if (value > current->data) {
            current = current->right;
        } else {
            // Значение уже существует в дереве
            cout << "Значение " << value << " уже существует!" << endl;
            delete newNode;
            return false;
        }
    }

    // Нашли место для вставки
    if (value < parent->data) {
        parent->left = newNode;
        cout << value << " вставлен как левый ребенок " << parent->data << endl;
    } else {
        parent->right = newNode;
        cout << value << " вставлен как правый ребенок " << parent->data << endl;
    }

    size++;
    return true;
}

// Поиск элемента в дереве (итеративный)
bool BinaryTree::contains(int value) const {
    Node* current = root;

    while (current) {
        if (value == current->data) {
            return true;
        } else if (value < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return false;
}

// === МЕТОДЫ ДЛЯ РАБОТЫ С УДАЛЕНИЕМ ===

// Поиск минимального узла в поддереве
BinaryTree::Node* BinaryTree::findMinNode(Node* node) {
    if (!node) return nullptr;

    while (node->left) {
        node = node->left;
    }
    return node;
}

// Поиск максимального узла в поддереве
BinaryTree::Node* BinaryTree::findMaxNode(Node* node) {
    if (!node) return nullptr;

    while (node->right) {
        node = node->right;
    }
    return node;
}

// Найти узел и его родителя
bool BinaryTree::findNodeAndParent(int value, Node* &node, Node* &parent) {
    node = root;
    parent = nullptr;

    while (node) {
        if (value == node->data) {
            return true;
        }

        parent = node;
        if (value < node->data) {
            node = node->left;
        } else {
            node = node->right;
        }
    }

    return false;
}

// 1. Стандартное удаление узла BST
bool BinaryTree::remove(int value) {
    cout << "Попытка стандартного удаления: " << value << endl;

    if (!root) {
        cout << "Дерево пустое!" << endl;
        return false;
    }

    if (!contains(value)) {
        cout << "Значение " << value << " не найдено!" << endl;
        return false;
    }

    // Рекурсивно удаляем узел
    root = deleteNodeBST(root, value);
    size--;
    cout << "Значение " << value << " удалено (стандартное удаление)" << endl;
    return true;
}

// Рекурсивное удаление узла BST
BinaryTree::Node* BinaryTree::deleteNodeBST(Node* node, int value) {
    if (!node) return nullptr;

    // Ищем узел для удаления
    if (value < node->data) {
        node->left = deleteNodeBST(node->left, value);
    } else if (value > node->data) {
        node->right = deleteNodeBST(node->right, value);
    } else {
        // Узел найден

        // Случай 1: Узел - лист (нет детей)
        if (!node->left && !node->right) {
            cout << "Удаление листа: " << node->data << endl;
            delete node;
            return nullptr;
        }
        // Случай 2: Узел имеет одного ребенка
        else if (!node->left) {
            cout << "Узел имеет только правого ребенка" << endl;
            Node* temp = node->right;
            delete node;
            return temp;
        } else if (!node->right) {
            cout << "Узел имеет только левого ребенка" << endl;
            Node* temp = node->left;
            delete node;
            return temp;
        }
        // Случай 3: Узел имеет двух детей
        else {
            cout << "Узел имеет двух детей, ищем преемника..." << endl;

            // Находим минимальный узел в правом поддереве
            Node* successor = findMinNode(node->right);

            // Копируем значение преемника в текущий узел
            node->data = successor->data;

            // Рекурсивно удаляем преемника
            node->right = deleteNodeBST(node->right, successor->data);
        }
    }

    return node;
}

// 2. Удаление узла и ВСЕХ его потомков
bool BinaryTree::removeWithSubtrees(int value) {
    cout << "Попытка удаления с поддеревьями: " << value << endl;

    Node* node = nullptr;
    Node* parent = nullptr;

    // Находим узел и его родителя
    if (!findNodeAndParent(value, node, parent)) {
        cout << "Значение " << value << " не найдено!" << endl;
        return false;
    }

    // Удаляем узел и все его поддерево
    deleteNodeWithSubtrees(node);

    // Обновляем ссылку у родителя
    if (parent) {
        if (parent->left == node) {
            parent->left = nullptr;
        } else {
            parent->right = nullptr;
        }
    } else {
        // Если parent == nullptr, значит удаляем корень
        root = nullptr;
    }

    // Пересчитываем размер
    size = 0;
    if (root) {
        // Подсчитываем узлы через обход в ширину
        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node* current = q.front();
            q.pop();
            size++;

            if (current->left) q.push(current->left);
            if (current->right) q.push(current->right);
        }
    }

    cout << "Узел " << value << " и все его потомки удалены" << endl;
    return true;
}

// Удаление узла и всех его потомков
void BinaryTree::deleteNodeWithSubtrees(Node* &node) {
    if (!node) return;

    cout << "Рекурсивное удаление поддерева с корнем: " << node->data << endl;

    // Сначала рекурсивно удаляем детей
    if (node->left) {
        deleteNodeWithSubtrees(node->left);
    }
    if (node->right) {
        deleteNodeWithSubtrees(node->right);
    }

    // Затем удаляем сам узел
    delete node;
    node = nullptr;
}

// === ОБХОДЫ ДЕРЕВА ===

// Центрированный обход (In-Order)
void BinaryTree::inOrderTraversal(Node* node, vector<int>& result) const {
    if (!node) return;

    inOrderTraversal(node->left, result);
    result.push_back(node->data);
    inOrderTraversal(node->right, result);
}

// Прямой обход (Pre-Order)
void BinaryTree::preOrderTraversal(Node* node, vector<int>& result) const {
    if (!node) return;

    result.push_back(node->data);
    preOrderTraversal(node->left, result);
    preOrderTraversal(node->right, result);
}

// Обратный обход (Post-Order)
void BinaryTree::postOrderTraversal(Node* node, vector<int>& result) const {
    if (!node) return;

    postOrderTraversal(node->left, result);
    postOrderTraversal(node->right, result);
    result.push_back(node->data);
}

// Публичные методы для обходов
vector<int> BinaryTree::inOrder() const {
    vector<int> result;
    inOrderTraversal(root, result);
    return result;
}

vector<int> BinaryTree::preOrder() const {
    vector<int> result;
    preOrderTraversal(root, result);
    return result;
}

vector<int> BinaryTree::postOrder() const {
    vector<int> result;
    postOrderTraversal(root, result);
    return result;
}

// Обход в ширину (по уровням)
vector<int> BinaryTree::levelOrder() const {
    vector<int> result;
    if (!root) return result;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        result.push_back(current->data);

        if (current->left) q.push(current->left);
        if (current->right) q.push(current->right);
    }

    return result;
}

// === ИНФОРМАЦИЯ О ДЕРЕВЕ ===

size_t BinaryTree::getSize() const {
    return size;
}

bool BinaryTree::isEmpty() const {
    return size == 0;
}

// Высота дерева
size_t BinaryTree::getHeight(Node* node) const {
    if (!node) return 0;

    size_t leftHeight = getHeight(node->left);
    size_t rightHeight = getHeight(node->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

size_t BinaryTree::getHeight() const {
    return getHeight(root);
}

// Минимальное значение в дереве
int BinaryTree::findMin() const {
    if (!root) {
        throw runtime_error("Дерево пустое!");
    }

    Node* current = root;
    while (current->left) {
        current = current->left;
    }
    return current->data;
}

// Максимальное значение в дереве
int BinaryTree::findMax() const {
    if (!root) {
        throw runtime_error("Дерево пустое!");
    }

    Node* current = root;
    while (current->right) {
        current = current->right;
    }
    return current->data;
}

// === ВЫВОД И ВИЗУАЛИЗАЦИЯ ===

// Визуализация дерева (корень сверху)
void BinaryTree::printTree(Node* node, const std::string& prefix, bool isLeft, bool isRoot) const {
    if (!node) return;

    // Выводим текущий узел
    std::cout << prefix;

    if (!isRoot) {
        std::cout << (isLeft ? "├── " : "└── ");
    } else {
        std::cout << "    "; // Для корня без соединительных линий
    }

    std::cout << node->data << std::endl;

    // Строим префикс для детей
    std::string newPrefix = prefix;
    if (!isRoot) {
        newPrefix += (isLeft ? "│   " : "    ");
    } else {
        newPrefix += "    ";
    }

    // Рекурсивно выводим детей
    // Сначала ЛЕВОЕ поддерево, потом ПРАВОЕ
    if (node->left) {
        printTree(node->left, newPrefix, true, false);
    }

    if (node->right) {
        printTree(node->right, newPrefix, false, false);
    }
}

// Основной метод печати
void BinaryTree::print() const {
    if (!root) {
        std::cout << "Дерево пустое!" << std::endl;
        return;
    }

    std::cout << "\n=== СТРУКТУРА ДЕРЕВА ===" << std::endl;
    std::cout << "Размер: " << size << ", Высота: " << getHeight() << std::endl;

    // Отдельно выводим корень
    std::cout << "    " << root->data << std::endl;

    // Выводим поддеревья в правильном порядке
    if (root->left) {
        printTree(root->left, "    ", true, false);
    }
    if (root->right) {
        printTree(root->right, "    ", false, false);
    }

    std::cout << "=======================" << std::endl;
}

// Вспомогательные методы печати обходов
void BinaryTree::printInOrder() const {
    vector<int> result = inOrder();
    cout << "In-Order обход: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;
}

void BinaryTree::printPreOrder() const {
    vector<int> result = preOrder();
    cout << "Pre-Order обход: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;
}

void BinaryTree::printPostOrder() const {
    vector<int> result = postOrder();
    cout << "Post-Order обход: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;
}

void BinaryTree::printLevelOrder() const {
    vector<int> result = levelOrder();
    cout << "Level-Order обход: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;
}

// Проверка, является ли дерево BST
bool BinaryTree::isBST() const {
    if (!root) return true;

    stack<Node*> s;
    Node* current = root;
    int prevValue = INT_MIN;
    bool first = true;

    // In-order обход (итеративный)
    while (current || !s.empty()) {
        while (current) {
            s.push(current);
            current = current->left;
        }

        current = s.top();
        s.pop();

        if (!first && current->data <= prevValue) {
            return false;
        }

        first = false;
        prevValue = current->data;
        current = current->right;
    }

    return true;
}

// Очистка всего дерева
void BinaryTree::clear() {
    cout << "Очистка всего дерева..." << endl;
    clearTree(root);
    root = nullptr;
    size = 0;
}