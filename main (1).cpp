#include <iostream>
#include <limits>
#include <string>
#include <utility>

#include "BSTree.hpp"

// Все элементы программы находятся в пространстве имён bst
namespace bst {

// ---------------------------------------------------------------
// Ввод с проверкой корректности
// ---------------------------------------------------------------

// Читает целое число из диапазона [minValue, maxValue].
// Запрос повторяется, пока не будет введено корректное число.
// Возвращает false, только если ввод закончился (конец файла/потока).
bool readInt(const std::string& prompt, int minValue, int maxValue, int& result) {
    while (true) {
        std::cout << prompt;

        int number = 0;
        if (std::cin >> number) {
            // после числа в строке не должно быть лишних символов (например, "12abc")
            std::string rest;
            std::getline(std::cin, rest);
            if (rest.find_first_not_of(" \t\r") != std::string::npos) {
                std::cout << "Error: extra characters after the number. Try again.\n";
            } else if (number < minValue || number > maxValue) {
                std::cout << "Error: the number must be from " << minValue
                          << " to " << maxValue << ". Try again.\n";
            } else {
                result = number;
                return true;
            }
        } else {
            if (std::cin.eof()) {
                return false;  // ввод закончился
            }
            // введено не число (или число слишком большое)
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error: please enter an integer number. Try again.\n";
        }
    }
}

// Читает любое целое число типа int
bool readValue(const std::string& prompt, int& result) {
    return readInt(prompt, std::numeric_limits<int>::min(),
                   std::numeric_limits<int>::max(), result);
}

// Читает непустую строку (имя файла). Возвращает false, если ввод закончился
bool readLine(const std::string& prompt, std::string& result) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line.empty()) {
            std::cout << "Error: the name must not be empty. Try again.\n";
        } else {
            result = line;
            return true;
        }
    }
}

// ---------------------------------------------------------------
// Меню и действия
// ---------------------------------------------------------------

void printMenu() {
    std::cout << "\n========== Binary search tree ==========\n";
    std::cout << " 1  - Insert a node\n";
    std::cout << " 2  - Remove a node\n";
    std::cout << " 3  - Search for a value\n";
    std::cout << " 4  - Preorder traversal (root, left, right)\n";
    std::cout << " 5  - Inorder traversal (left, root, right)\n";
    std::cout << " 6  - Postorder traversal (left, right, root)\n";
    std::cout << " 7  - Print the tree\n";
    std::cout << " 8  - Delete the whole tree\n";
    std::cout << " 9  - Merge n trees into the current tree\n";
    std::cout << " 10 - Save the tree to a file\n";
    std::cout << " 11 - Read the tree from a file\n";
    std::cout << " 12 - Demo: copy constructor\n";
    std::cout << " 13 - Demo: assignment operator\n";
    std::cout << " 14 - Demo: move constructor and move assignment\n";
    std::cout << " 0  - Exit\n";
    std::cout << "========================================\n";
}

void actionInsert(BSTree& tree) {
    int value = 0;
    if (!readValue("Enter a value to insert: ", value)) {
        return;
    }
    if (tree.insert(value)) {
        std::cout << "The value " << value << " was added.\n";
    } else {
        std::cout << "The value " << value << " is already in the tree.\n";
    }
}

void actionRemove(BSTree& tree) {
    if (tree.isEmpty()) {
        std::cout << "The tree is empty, nothing to remove.\n";
        return;
    }
    int value = 0;
    if (!readValue("Enter a value to remove: ", value)) {
        return;
    }
    if (tree.remove(value)) {
        std::cout << "The value " << value << " was removed.\n";
    } else {
        std::cout << "The value " << value << " is not in the tree.\n";
    }
}

void actionSearch(const BSTree& tree) {
    int value = 0;
    if (!readValue("Enter a value to search for: ", value)) {
        return;
    }
    if (tree.contains(value)) {
        std::cout << "The value " << value << " is in the tree.\n";
    } else {
        std::cout << "The value " << value << " is not in the tree.\n";
    }
}

// choice: 4 - прямой, 5 - симметричный, 6 - обратный обход
void actionTraversal(const BSTree& tree, int choice) {
    if (tree.isEmpty()) {
        std::cout << "The tree is empty.\n";
        return;
    }
    if (choice == 4) {
        std::cout << "Preorder: ";
        tree.preOrder();
    } else if (choice == 5) {
        std::cout << "Inorder: ";
        tree.inOrder();
    } else {
        std::cout << "Postorder: ";
        tree.postOrder();
    }
    std::cout << "\n";
}

void actionPrint(const BSTree& tree) {
    std::cout << "The tree (root is on the left, right subtree is above):\n";
    std::cout << tree;  // перегруженный оператор вывода
}

void actionClear(BSTree& tree) {
    tree.clear();
    std::cout << "The tree was deleted.\n";
}

// Слияние n деревьев. Пользователь вводит n новых деревьев,
// затем они сливаются вместе с текущим деревом.
void actionMerge(BSTree& tree) {
    const int MAX_TREES = 5;
    const int MAX_ELEMENTS = 20;

    int n = 0;
    if (!readInt("How many trees to merge with the current tree (1-5): ", 1, MAX_TREES, n)) {
        return;
    }

    // Массив указателей на деревья: [0] - текущее дерево, [1..n] - новые
    BSTree** trees = new BSTree*[n + 1];
    trees[0] = &tree;
    for (int i = 1; i <= n; i++) {
        trees[i] = new BSTree();
    }

    bool inputOk = true;
    for (int i = 1; i <= n && inputOk; i++) {
        std::cout << "--- Tree " << i << " ---\n";
        int count = 0;
        if (!readInt("How many values (0-20): ", 0, MAX_ELEMENTS, count)) {
            inputOk = false;
            break;
        }
        for (int j = 1; j <= count; j++) {
            int value = 0;
            if (!readValue("Value " + std::to_string(j) + ": ", value)) {
                inputOk = false;
                break;
            }
            if (!trees[i]->insert(value)) {
                std::cout << "The value " << value << " is already in this tree, skipped.\n";
            }
        }
    }

    if (inputOk) {
        tree = BSTree::mergeTrees(trees, n + 1);  // присваивание с перемещением
        std::cout << "Merge is done. The current tree has " << tree.size() << " nodes.\n";
    }

    // Освобождаем память: новые деревья и сам массив указателей
    for (int i = 1; i <= n; i++) {
        delete trees[i];
    }
    delete[] trees;
}

void actionSave(const BSTree& tree) {
    std::string filename;
    if (!readLine("Enter the file name: ", filename)) {
        return;
    }
    if (tree.saveToFile(filename)) {
        std::cout << "The tree (" << tree.size() << " nodes) was saved to \"" << filename << "\".\n";
    } else {
        std::cout << "Error: cannot write to the file \"" << filename << "\".\n";
    }
}

void actionLoad(BSTree& tree) {
    std::string filename;
    if (!readLine("Enter the file name: ", filename)) {
        return;
    }
    if (tree.loadFromFile(filename)) {
        std::cout << "The tree was read from \"" << filename << "\" (" << tree.size() << " nodes).\n";
    } else {
        std::cout << "Error: cannot read the tree from \"" << filename
                  << "\" (file not found or wrong format). The current tree was not changed.\n";
    }
}

// Демонстрация конструктора копирования
void demoCopy(const BSTree& tree) {
    BSTree copy(tree);  // конструктор копирования

    std::cout << "A copy of the tree was created.\n";
    int value = 0;
    if (!readValue("Enter a value to insert into the COPY only: ", value)) {
        return;
    }
    copy.insert(value);

    std::cout << "Original (inorder): ";
    tree.inOrder();
    std::cout << "\nCopy     (inorder): ";
    copy.inOrder();
    std::cout << "\nThe original did not change, the trees are independent.\n";
}

// Демонстрация оператора присваивания
void demoAssign(const BSTree& tree) {
    BSTree other;
    other.insert(100);
    other.insert(50);
    other.insert(150);

    std::cout << "Tree 'other' before assignment (inorder): ";
    other.inOrder();
    std::cout << "\n";

    other = tree;  // оператор присваивания: старое содержимое other удаляется

    std::cout << "Tree 'other' after  assignment (inorder): ";
    other.inOrder();
    std::cout << "\n";
    if (tree.isEmpty()) {
        std::cout << "(the current tree is empty, so 'other' became empty)\n";
    }
}

// Демонстрация конструктора перемещения и присваивания с перемещением
void demoMove(const BSTree& tree) {
    BSTree source(tree);              // копия, чтобы не потерять текущее дерево
    BSTree moved(std::move(source));  // конструктор перемещения

    std::cout << "After the move constructor:\n";
    std::cout << "  source is empty: " << (source.isEmpty() ? "yes" : "no") << "\n";
    std::cout << "  moved (inorder): ";
    moved.inOrder();
    std::cout << "\n";

    BSTree target;
    target = std::move(moved);        // присваивание с перемещением

    std::cout << "After the move assignment:\n";
    std::cout << "  moved is empty: " << (moved.isEmpty() ? "yes" : "no") << "\n";
    std::cout << "  target (inorder): ";
    target.inOrder();
    std::cout << "\n";
}

// Главный цикл программы: меню обновляется после каждого действия
void runMenu() {
    BSTree tree;

    while (true) {
        printMenu();

        int choice = 0;
        if (!readInt("Your choice: ", 0, 14, choice)) {
            break;  // ввод закончился
        }
        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:  actionInsert(tree); break;
            case 2:  actionRemove(tree); break;
            case 3:  actionSearch(tree); break;
            case 4:
            case 5:
            case 6:  actionTraversal(tree, choice); break;
            case 7:  actionPrint(tree); break;
            case 8:  actionClear(tree); break;
            case 9:  actionMerge(tree); break;
            case 10: actionSave(tree); break;
            case 11: actionLoad(tree); break;
            case 12: demoCopy(tree); break;
            case 13: demoAssign(tree); break;
            case 14: demoMove(tree); break;
        }
    }
}

}  // namespace bst

int main() {
    bst::runMenu();
    return 0;
}
