// BinaryTree.h
#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <stdexcept>
#include <string>

class BinaryTree {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;

        Node(int value) : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root;
    size_t size;

    // ПРИВАТНЫЕ ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ
    Node* copyTree(Node* node);
    void clearTree(Node* node);
    Node* findMinNode(Node* node);
    Node* findMaxNode(Node* node);
    Node* deleteNodeBST(Node* node, int value);
    void deleteNodeWithSubtrees(Node* &node);
    bool findNodeAndParent(int value, Node* &node, Node* &parent);

    // Обходы дерева
    void inOrderTraversal(Node* node, std::vector<int>& result) const;
    void preOrderTraversal(Node* node, std::vector<int>& result) const;
    void postOrderTraversal(Node* node, std::vector<int>& result) const;

    // Высота дерева
    size_t getHeight(Node* node) const;

    // Визуализация дерева
    void printTree(Node* node, const std::string& prefix, bool isLeft, bool isRoot) const;

public:
    // Конструкторы и деструктор
    BinaryTree();
    BinaryTree(const BinaryTree& other);
    ~BinaryTree();

    // Оператор присваивания
    BinaryTree& operator=(const BinaryTree& other);

    // Основные операции
    bool insert(int value);
    bool contains(int value) const;
    bool remove(int value);
    bool removeWithSubtrees(int value);
    void clear();

    // Обходы дерева
    std::vector<int> inOrder() const;
    std::vector<int> preOrder() const;
    std::vector<int> postOrder() const;
    std::vector<int> levelOrder() const;

    // Информация о дереве
    size_t getSize() const;
    bool isEmpty() const;
    size_t getHeight() const;
    int findMin() const;
    int findMax() const;

    // Вывод и визуализация
    void print() const;
    void printInOrder() const;
    void printPreOrder() const;
    void printPostOrder() const;
    void printLevelOrder() const;

    // Проверка, является ли деревом поиска
    bool isBST() const;
};

#endif // BINARYTREE_H