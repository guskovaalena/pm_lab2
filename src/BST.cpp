#include "BST.h"

BSTNode::BSTNode(const std::string& k, const Student& s)
    : key(k), students({s}), left(nullptr), right(nullptr) {}

void BST::insert(BSTNode*& node, const Student& s) {
    if (node == nullptr) {
        node = new BSTNode(s.getFullName(), s);
        return;
    }
    if (s.getFullName() < node->key)
        insert(node->left, s);
    else if (s.getFullName() > node->key)
        insert(node->right, s);
    else
        node->students.push_back(s);
}

std::vector<Student> BST::search(BSTNode* node, const std::string& key) const {
    if (node == nullptr) return {};
    if (key < node->key)
        return search(node->left, key);
    else if (key > node->key)
        return search(node->right, key);
    else
        return node->students;
}

void BST::clear(BSTNode* node) {
    if (node) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

BST::BST() : root(nullptr) {}
BST::~BST() { clear(root); }

void BST::insert(const Student& s) { insert(root, s); }
std::vector<Student> BST::search(const std::string& key) const { return search(root, key); }