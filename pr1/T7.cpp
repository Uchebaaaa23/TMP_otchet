
#include <iostream>
#include <stdexcept>

struct Value {
    int value;
};

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};

void createNodeA(Node* root, int value) {
    root = new Node(value);

    delete root;
}

void createNodeB(Node*& root, int value) {
    if (root != nullptr) {
        throw std::logic_error(
            "createNodeB expects a null pointer"
        );
    }

    root = new Node(value);
}

int main() {
    Value item{};
    item.value = 10;

    std::cout << "Value: " << item.value << '\n';

    Node first(10);
    Node second{10};

    std::cout << "First: " << first.value << '\n';
    std::cout << "Second: " << second.value << '\n';

    Node node{10};
    Node* pointer = &node;

    std::cout << "Pointer: " << pointer->value << '\n';
    std::cout << "Dereference: " << (*pointer).value << '\n';

    Node* dynamicNode = new Node(10);
    dynamicNode->value = 25;

    std::cout << "Dynamic node: "
              << dynamicNode->value << '\n';

    delete dynamicNode;
    dynamicNode = nullptr;

    Node* root = nullptr;

    createNodeA(root, 10);

    std::cout << "After createNodeA: "
              << (root == nullptr) << '\n';

    createNodeB(root, 10);

    std::cout << "After createNodeB: "
              << root->value << '\n';

    delete root;
    root = nullptr;

    Node* tree = nullptr;

    try {
        tree = new Node(8);
        tree->left = new Node(3);
        tree->right = new Node(10);

        std::cout << "Tree root: " << tree->value << '\n';
        std::cout << "Left child: " << tree->left->value << '\n';
        std::cout << "Right child: " << tree->right->value << '\n';
    }
    catch (...) {
        if (tree != nullptr) {
            delete tree->left;
            delete tree->right;
            delete tree;
        }

        throw;
    }

    delete tree->left;
    delete tree->right;
    delete tree;
    tree = nullptr;

    Node* pointerToNode = new Node(15);
    const Node* pointerToConst = pointerToNode;
    Node* const constPointer = nullptr;

    std::cout << "Pointer to const: "
              << pointerToConst->value << '\n';

    std::cout << "Const pointer is null: "
              << (constPointer == nullptr) << '\n';

    delete pointerToNode;
    pointerToNode = nullptr;

    return 0;
}
