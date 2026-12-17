#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

struct Node {
    int value;
    Node* left;
    Node* right;
    explicit Node(int number) : value(number), left(nullptr), right(nullptr) {}
};

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }
    if (value < root->value) insertNode(root->left, value);
    else insertNode(root->right, value);
}

Node* buildTree(const std::vector<int>& values) {
    Node* root = nullptr;
    try {
        for (int value : values) insertNode(root, value);
    } catch (...) {
        destroyTree(root);
        throw;
    }
    return root;
}

bool contains(const Node* root, int value) {
    if (root == nullptr) return false;
    if (value == root->value) return true;
    if (value < root->value) return contains(root->left, value);
    return contains(root->right, value);
}

void collectInorder(const Node* root, std::vector<int>& values) {
    if (root == nullptr) return;
    collectInorder(root->left, values);
    values.push_back(root->value);
    collectInorder(root->right, values);
}

int main() {
    const std::vector<int> values{8, 3, 10, 1, 6, 14, 4, 7, 13, 8};
    Node* root = buildTree(values);
    std::cout << std::boolalpha;
    std::cout << "Contains 7: " << contains(root, 7) << '\n';
    std::cout << "Contains 99: " << contains(root, 99) << '\n';

    std::vector<int> ordered;
    collectInorder(root, ordered);
    std::cout << "Inorder:";
    for (int value : ordered) std::cout << ' ' << value;
    std::cout << '\n';
    std::cout << "Sorted: "
              << std::is_sorted(ordered.begin(), ordered.end()) << '\n';

    destroyTree(root);
    root = nullptr;
    return 0;
}
