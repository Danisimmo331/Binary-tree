#include "BSTree.hpp"

#include <fstream>
#include <utility>

namespace bst {

// ---------------------------------------------------------------
// Вспомогательные функции
// ---------------------------------------------------------------

// Добавляет значение в поддерево с корнем node, возвращает новый корень поддерева
BSTree::Node* BSTree::insertNode(Node* node, int value, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return new Node(value);
    }
    if (value < node->data) {
        node->left = insertNode(node->left, value, inserted);
    } else if (value > node->data) {
        node->right = insertNode(node->right, value, inserted);
    }
    // если value == node->data, такое значение уже есть: ничего не делаем
    return node;
}

// Удаляет значение из поддерева с корнем node, возвращает новый корень поддерева
BSTree::Node* BSTree::removeNode(Node* node, int value, bool& removed) {
    if (node == nullptr) {
        return nullptr;  // значения нет в дереве
    }

    if (value < node->data) {
        node->left = removeNode(node->left, value, removed);
    } else if (value > node->data) {
        node->right = removeNode(node->right, value, removed);
    } else {
        // нашли удаляемый узел
        removed = true;

        if (node->left == nullptr) {         // нет левого потомка (лист или только правый)
            Node* child = node->right;
            delete node;
            return child;
        }
        if (node->right == nullptr) {        // нет правого потомка
            Node* child = node->left;
            delete node;
            return child;
        }

        // Два потомка: ищем минимальный узел в правом поддереве,
        // переносим его значение в текущий узел и удаляем минимальный узел
        Node* minNode = node->right;
        while (minNode->left != nullptr) {
            minNode = minNode->left;
        }
        node->data = minNode->data;
        bool temp = false;
        node->right = removeNode(node->right, minNode->data, temp);
    }
    return node;
}

// Создаёт копию поддерева
BSTree::Node* BSTree::copyNode(const Node* node) {
    if (node == nullptr) {
        return nullptr;
    }
    Node* newNode = new Node(node->data);
    newNode->left = copyNode(node->left);
    newNode->right = copyNode(node->right);
    return newNode;
}

// Удаляет поддерево (сначала потомков, потом сам узел)
void BSTree::destroyNode(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroyNode(node->left);
    destroyNode(node->right);
    delete node;
}

int BSTree::countNodes(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + countNodes(node->left) + countNodes(node->right);
}

void BSTree::preOrderNode(const Node* node, std::ostream& out) {
    if (node == nullptr) {
        return;
    }
    out << node->data << " ";
    preOrderNode(node->left, out);
    preOrderNode(node->right, out);
}

void BSTree::inOrderNode(const Node* node, std::ostream& out) {
    if (node == nullptr) {
        return;
    }
    inOrderNode(node->left, out);
    out << node->data << " ";
    inOrderNode(node->right, out);
}

void BSTree::postOrderNode(const Node* node, std::ostream& out) {
    if (node == nullptr) {
        return;
    }
    postOrderNode(node->left, out);
    postOrderNode(node->right, out);
    out << node->data << " ";
}

// Печать "боком": сначала правое поддерево, потом узел, потом левое
void BSTree::printNode(const Node* node, int level, std::ostream& out) {
    if (node == nullptr) {
        return;
    }
    printNode(node->right, level + 1, out);
    for (int i = 0; i < level; i++) {
        out << "    ";
    }
    out << node->data << "\n";
    printNode(node->left, level + 1, out);
}

// Записывает значения поддерева в поток в порядке прямого обхода (по одному в строке)
void BSTree::writeNode(const Node* node, std::ostream& out) {
    if (node == nullptr) {
        return;
    }
    out << node->data << "\n";
    writeNode(node->left, out);
    writeNode(node->right, out);
}

// Добавляет в это дерево все значения из поддерева node
void BSTree::mergeNode(const Node* node) {
    if (node == nullptr) {
        return;
    }
    insert(node->data);
    mergeNode(node->left);
    mergeNode(node->right);
}

// ---------------------------------------------------------------
// Конструкторы, деструктор, операторы присваивания
// ---------------------------------------------------------------

BSTree::BSTree() : root(nullptr) {
}

BSTree::BSTree(const BSTree& other) : root(copyNode(other.root)) {
}

BSTree::BSTree(BSTree&& other) noexcept : root(other.root) {
    other.root = nullptr;  // other остаётся пустым деревом
}

BSTree::~BSTree() {
    destroyNode(root);
}

BSTree& BSTree::operator=(const BSTree& other) {
    if (this != &other) {
        Node* newRoot = copyNode(other.root);  // сначала делаем копию
        destroyNode(root);                     // потом удаляем старое содержимое
        root = newRoot;
    }
    return *this;
}

BSTree& BSTree::operator=(BSTree&& other) noexcept {
    if (this != &other) {
        destroyNode(root);
        root = other.root;
        other.root = nullptr;
    }
    return *this;
}

// ---------------------------------------------------------------
// Основные операции
// ---------------------------------------------------------------

bool BSTree::insert(int value) {
    bool inserted = false;
    root = insertNode(root, value, inserted);
    return inserted;
}

bool BSTree::remove(int value) {
    bool removed = false;
    root = removeNode(root, value, removed);
    return removed;
}

void BSTree::clear() {
    destroyNode(root);
    root = nullptr;
}

bool BSTree::contains(int value) const {
    const Node* current = root;
    while (current != nullptr) {
        if (value == current->data) {
            return true;
        }
        if (value < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return false;
}

bool BSTree::isEmpty() const {
    return root == nullptr;
}

int BSTree::size() const {
    return countNodes(root);
}

void BSTree::merge(const BSTree& other) {
    if (this != &other) {
        mergeNode(other.root);
    }
}

BSTree BSTree::mergeTrees(const BSTree* const* trees, int count) {
    BSTree result;
    for (int i = 0; i < count; i++) {
        if (trees[i] != nullptr) {
            result.merge(*trees[i]);
        }
    }
    return result;
}

// ---------------------------------------------------------------
// Обходы и вывод
// ---------------------------------------------------------------

void BSTree::preOrder(std::ostream& out) const {
    preOrderNode(root, out);
}

void BSTree::inOrder(std::ostream& out) const {
    inOrderNode(root, out);
}

void BSTree::postOrder(std::ostream& out) const {
    postOrderNode(root, out);
}

void BSTree::print(std::ostream& out) const {
    if (root == nullptr) {
        out << "(the tree is empty)\n";
        return;
    }
    printNode(root, 0, out);
}

std::ostream& operator<<(std::ostream& out, const BSTree& tree) {
    tree.print(out);
    return out;
}

// ---------------------------------------------------------------
// Работа с файлом
// ---------------------------------------------------------------

bool BSTree::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        return false;  // не удалось открыть файл для записи
    }
    file << size() << "\n";
    writeNode(root, file);
    return file.good();
}

bool BSTree::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        return false;  // файл не найден или недоступен
    }

    int count = 0;
    if (!(file >> count) || count < 0) {
        return false;  // неверное количество узлов
    }

    // Читаем во временное дерево, чтобы при ошибке не испортить текущее
    BSTree loaded;
    for (int i = 0; i < count; i++) {
        int value = 0;
        if (!(file >> value)) {
            return false;  // значений меньше, чем указано, или это не числа
        }
        loaded.insert(value);
    }

    file >> std::ws;  // пропускаем пробелы и переводы строк в конце файла
    if (!file.eof()) {
        return false;  // в файле есть лишние данные после указанных значений
    }

    *this = std::move(loaded);
    return true;
}

}  // namespace bst
