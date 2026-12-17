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
        : value(number), left(nullptr), right(nullptr) {}
};

void createNodeA(Node* root, int value) {
    root = new Node(value);
    delete root;
}

void createNodeB(Node*& root, int value) {
    if (root != nullptr)
        throw std::logic_error("createNodeB expects a null pointer");
    root = new Node(value);
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    Value item{};
    item.value = 10;
    std::cout << item.value << '\n';

    Node first(10);
    Node second{10};
    Node* pointer = &first;
    std::cout << pointer->value << '\n';
    std::cout << (*pointer).value << '\n';

    Node* dynamicNode = new Node(10);
    dynamicNode->value = 25;
    std::cout << dynamicNode->value << '\n';
    delete dynamicNode;
    dynamicNode = nullptr;

    Node* root = nullptr;
    createNodeA(root, 10);
    createNodeB(root, 10);
    std::cout << root->value << '\n';
    delete root;
    root = nullptr;

    root = nullptr;
    try {
        root = new Node(8);
        root->left = new Node(3);
        root->right = new Node(10);
        std::cout << root->value << '\n'
                  << root->left->value << '\n'
                  << root->right->value << '\n';
    } catch (...) {
        if (root != nullptr) {
            delete root->left;
            delete root->right;
            delete root;
        }
        throw;
    }
    delete root->left;
    delete root->right;
    delete root;
    root = nullptr;

    const Node* pointerToConst = nullptr;
    Node* const constPointer = nullptr;
    (void)pointerToConst;
    (void)constPointer;
    (void)second;
    return 0;
}
