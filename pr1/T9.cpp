
#include <iostream>
#include <vector>
#include <algorithm>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number), left(nullptr), right(nullptr) {}
};

// Удаление дерева
void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

// 9.2. Рекурсивная вставка
void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }

    if (value < root->value) {
        insertNode(root->left, value);
    } else {
        insertNode(root->right, value);
    }
}

// 9.5. Построение дерева из вектора
Node* buildTree(const std::vector<int>& values) {
    Node* root = nullptr;

    try {
        for (int value : values) {
            insertNode(root, value);
        }
    } catch (...) {
        destroyTree(root);
        throw;
    }

    return root;
}

// 9.7. Поиск значения
bool contains(const Node* root, int value) {
    if (root == nullptr) {
        return false;
    }

    if (value == root->value) {
        return true;
    }

    if (value < root->value) {
        return contains(root->left, value);
    }

    return contains(root->right, value);
}

// 9.8. Симметричный обход
void collectInorder(
    const Node* root,
    std::vector<int>& values
) {
    if (root == nullptr) {
        return;
    }

    collectInorder(root->left, values);
    values.push_back(root->value);
    collectInorder(root->right, values);
}

// Вывод дерева в симметричном порядке
void printValues(const std::vector<int>& values) {
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> values = {
        8, 3, 10, 1, 6, 14, 4, 7, 13
    };

    Node* root = buildTree(values);

    std::cout << "Inorder: ";
    std::vector<int> ordered;
    collectInorder(root, ordered);
    printValues(ordered);

    std::cout << "Is sorted: "
              << std::boolalpha
              << std::is_sorted(
                     ordered.begin(),
                     ordered.end()
                 )
              << '\n';

    std::cout << "Contains 6: "
              << contains(root, 6) << '\n';

    std::cout << "Contains 5: "
              << contains(root, 5) << '\n';

    insertNode(root, 8);

    std::cout << "After inserting 8: ";
    ordered.clear();
    collectInorder(root, ordered);
    printValues(ordered);

    std::cout << "Contains 8: "
              << contains(root, 8) << '\n';

    destroyTree(root);
    root = nullptr;

    std::cout << "Tree destroyed: "
              << (root == nullptr) << '\n';

    Node* emptyTree = buildTree({});
    std::cout << "Empty tree: "
              << (emptyTree == nullptr) << '\n';

    destroyTree(emptyTree);
    emptyTree = nullptr;

    return 0;
}
