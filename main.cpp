// main.cpp
#include "BinaryTree.h"
#include <iostream>
#ifdef _WIN32
    #include <windows.h>
#endif

using namespace std;

int main() {

    SetConsoleOutputCP(CP_UTF8);

    cout << "=== ДЕМОНСТРАЦИЯ БИНАРНОГО ДЕРЕВА ПОИСКА ===" << endl << endl;

    // 1. Создание дерева
    BinaryTree tree;

    // 2. Вставка элементов
    cout << "\n1. ВСТАВКА ЭЛЕМЕНТОВ:" << endl;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    tree.insert(35);
    tree.insert(45);
    tree.insert(65);
    tree.insert(85);
    tree.insert(55);
    tree.insert(15);
    tree.insert(25);

    // 3. Вывод информации
    cout << "\n2. ИНФОРМАЦИЯ О ДЕРЕВЕ:" << endl;
    tree.print();

    cout << "\n3. ОБХОДЫ ДЕРЕВА:" << endl;
    tree.printInOrder();
    tree.printPreOrder();
    tree.printPostOrder();
    tree.printLevelOrder();

    cout << "\nМинимальное значение: " << tree.findMin() << endl;
    cout << "Максимальное значение: " << tree.findMax() << endl;
    cout << "Высота дерева: " << tree.getHeight() << endl;
    cout << "Размер дерева: " << tree.getSize() << endl;

    // 4. Поиск элементов
    cout << "\n4. ПОИСК ЭЛЕМЕНТОВ:" << endl;
    cout << "Содержит 40? " << (tree.contains(40) ? "Да" : "Нет") << endl;
    cout << "Содержит 90? " << (tree.contains(90) ? "Да" : "Нет") << endl;

    // 5. Стандартное удаление (BST удаление)
    cout << "\n5. СТАНДАРТНОЕ УДАЛЕНИЕ (узел 30):" << endl;
    tree.remove(30);
    tree.print();

    // 6. Удаление с поддеревьями
    cout << "\n6. УДАЛЕНИЕ С ПОДДЕРЕВЬЯМИ (узел 70 и все его потомки):" << endl;
    tree.removeWithSubtrees(70);
    tree.print();

    // 7. Проверка на BST
    cout << "\n7. ПРОВЕРКА:" << endl;
    cout << "Дерево является BST? " << (tree.isBST() ? "Да" : "Нет") << endl;

    // 8. Очистка дерева
    cout << "\n8. ОЧИСТКА ДЕРЕВА:" << endl;
    tree.clear();
    tree.print();

    // 9. Проверка конструктора копирования
    cout << "\n9. ПРОВЕРКА КОПИРОВАНИЯ:" << endl;
    BinaryTree tree2;
    tree2.insert(100);
    tree2.insert(50);
    tree2.insert(150);

    cout << "Оригинальное дерево:" << endl;
    tree2.print();

    BinaryTree tree3 = tree2; // Конструктор копирования
    cout << "Скопированное дерево:" << endl;
    tree3.print();

    // 10. Проверка оператора присваивания
    cout << "\n10. ПРОВЕРКА ОПЕРАТОРА ПРИСВАИВАНИЯ:" << endl;
    BinaryTree tree4;
    tree4 = tree3; // Оператор присваивания
    cout << "Присвоенное дерево:" << endl;
    tree4.print();

    std::cin.get();

    return 0;
}