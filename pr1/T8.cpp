
#include <iostream>
#include <stdexcept>
#include <algorithm>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};

// 8.1. Сумма чисел от 1 до n
long long sumTo(int n) {
    if (n < 0 || n > 100) {
        throw std::runtime_error(
            "n must be in the range 0..100"
        );
    }

    if (n == 0) {
        return 0;
    }

    return static_cast<long long>(n) + sumTo(n - 1);
}

// 8.4. Прямой обход
void printPreorder(const Node* root) {
    if (root == nullptr) {
        return;
    }

    std::cout << root->value << ' ';
    printPreorder(root->left);
    printPreorder(root->right);
}

// 8.4. Симметричный обход
void printInorder(const Node* root) {
    if (root == nullptr) {
        return;
    }

    printInorder(root->left);
    std::cout << root->value << ' ';
    printInorder(root->right);
}

// 8.4. Обратный обход
void printPostorder(const Node* root) {
    if (root == nullptr) {
        return;
    }

    printPostorder(root->left);
    printPostorder(root->right);
    std::cout << root->value << ' ';
}

// 8.5. Количество узлов
std::size_t countNodes(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1
        + countNodes(root->left)
        + countNodes(root->right);
}

// 8.6. Сумма поддерева
long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    long long leftSum = sumSubtree(root->left);
    long long rightSum = sumSubtree(root->right);

    return static_cast<long long>(root->value)
        + leftSum
        + rightSum;
}

// 8.7. Высота дерева
std::size_t treeHeight(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + std::max(
        treeHeight(root->left),
        treeHeight(root->right)
    );
}

// 8.8. Удаление дерева
void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}

int main() {
    try {
        // 8.1. Проверка рекурсивной суммы
        std::cout << "sumTo(4): " << sumTo(4) << '\n';
        std::cout << "sumTo(0): " << sumTo(0) << '\n';

        // 8.3. Ручное построение дерева
        Node* root = nullptr;

        try {
            root = new Node(8);
            root->left = new Node(3);
            root->right = new Node(10);
            root->left->left = new Node(1);
            root->left->right = new Node(6);
        }
        catch (...) {
            destroyTree(root);
            throw;
        }

        // 8.4. Три обхода
        std::cout << "Preorder: ";
        printPreorder(root);
        std::cout << '\n';

        std::cout << "Inorder: ";
        printInorder(root);
        std::cout << '\n';

        std::cout << "Postorder: ";
        printPostorder(root);
        std::cout << '\n';

        // 8.5. Количество узлов
        std::cout << "Node count: "
                  << countNodes(root) << '\n';

        // 8.6. Суммы поддеревьев
        std::cout << "Total sum: "
                  << sumSubtree(root) << '\n';

        std::cout << "Left subtree sum: "
                  << sumSubtree(root->left) << '\n';

        std::cout << "Right subtree sum: "
                  << sumSubtree(root->right) << '\n';

        // 8.7. Высота дерева
        std::cout << "Tree height: "
                  << treeHeight(root) << '\n';

        std::cout << "Empty tree count: "
                  << countNodes(nullptr) << '\n';

        std::cout << "Empty tree height: "
                  << treeHeight(nullptr) << '\n';

        // 8.8. Удаление дерева
        destroyTree(root);
        root = nullptr;

        std::cout << "Tree destroyed: "
                  << (root == nullptr) << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
