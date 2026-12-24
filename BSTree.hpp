#ifndef BSTREE_HPP
#define BSTREE_HPP

#include <iostream>
#include <string>

// Все элементы программы находятся в пространстве имён bst
namespace bst {

// Двоичное дерево поиска (Binary search tree).
// Значения в дереве не повторяются: слева от узла лежат меньшие значения,
// справа - большие.
class BSTree {
private:
    // Узел дерева. Структура скрыта внутри класса (инкапсуляция).
    struct Node {
        int data;
        Node* left;
        Node* right;

        Node(int value) : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root;  // указатель на корень (nullptr, если дерево пустое)

    // ---- Вспомогательные функции: работают с указателями на узлы ----
    static Node* insertNode(Node* node, int value, bool& inserted);
    static Node* removeNode(Node* node, int value, bool& removed);
    static Node* copyNode(const Node* node);
    static void destroyNode(Node* node);
    static int countNodes(const Node* node);
    static void preOrderNode(const Node* node, std::ostream& out);
    static void inOrderNode(const Node* node, std::ostream& out);
    static void postOrderNode(const Node* node, std::ostream& out);
    static void printNode(const Node* node, int level, std::ostream& out);
    static void writeNode(const Node* node, std::ostream& out);
    void mergeNode(const Node* node);

public:
    // 1. Конструктор по умолчанию (пустое дерево)
    BSTree();
    // 2. Конструктор копирования
    BSTree(const BSTree& other);
    // 3. Конструктор перемещения
    BSTree(BSTree&& other) noexcept;
    // 4. Деструктор
    ~BSTree();

    // 9. Оператор присваивания (с копированием) и с перемещением
    BSTree& operator=(const BSTree& other);
    BSTree& operator=(BSTree&& other) noexcept;

    // 5. Добавление узла. Возвращает false, если такое значение уже есть
    bool insert(int value);
    // 6. Удаление узла. Возвращает false, если значения нет в дереве
    bool remove(int value);
    // 7. Удаление всего дерева
    void clear();
    // 8. Поиск элемента
    bool contains(int value) const;

    bool isEmpty() const;
    int size() const;  // количество узлов

    // 10. Слияние деревьев
    void merge(const BSTree& other);  // добавить в это дерево все значения other
    // Слияние n деревьев: trees - массив из count указателей на деревья.
    // Возвращает новое дерево, в котором есть значения всех деревьев.
    static BSTree mergeTrees(const BSTree* const* trees, int count);

    // 11-13. Обходы дерева (значения печатаются через пробел)
    void preOrder(std::ostream& out = std::cout) const;   // прямой
    void inOrder(std::ostream& out = std::cout) const;    // симметричный
    void postOrder(std::ostream& out = std::cout) const;  // обратный

    // Вывод дерева "боком": корень слева, правое поддерево выше корня
    void print(std::ostream& out = std::cout) const;

    // 15-16. Файл: в первой строке количество узлов, дальше значения
    // в порядке прямого обхода (по одному в строке).
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};

// 14. Перегрузка оператора вывода
std::ostream& operator<<(std::ostream& out, const BSTree& tree);

}  // namespace bst

#endif
