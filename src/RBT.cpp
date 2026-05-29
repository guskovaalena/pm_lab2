#include "RBT.h"

RBTNode::RBTNode(const std::string& k, const Student& s)
    : key(k), students({s}), left(nullptr), right(nullptr), parent(nullptr), color(RED) {}

void RBT::rotateLeft(RBTNode* x) {
    RBTNode* y = x->right;
    x->right = y->left;
    if (y->left != nullptr) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == nullptr)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void RBT::rotateRight(RBTNode* x) {
    RBTNode* y = x->left;
    x->left = y->right;
    if (y->right != nullptr) y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == nullptr)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->right = x;
    x->parent = y;
}

void RBT::fixInsert(RBTNode* z) {
    while (z != root && z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            RBTNode* y = z->parent->parent->right;
            if (y != nullptr && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    rotateLeft(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(z->parent->parent);
            }
        } else {
            RBTNode* y = z->parent->parent->left;
            if (y != nullptr && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rotateRight(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateLeft(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

void RBT::insertNode(RBTNode*& root, RBTNode* parent, RBTNode* newNode) {
    if (root == nullptr) {
        root = newNode;
        newNode->parent = parent;
        fixInsert(newNode);
        return;
    }
    if (newNode->key < root->key) {
        insertNode(root->left, root, newNode);
    } else if (newNode->key > root->key) {
        insertNode(root->right, root, newNode);
    } else {
        // ключ совпадает – добавляем студента в существующий узел
        root->students.push_back(newNode->students[0]);
        delete newNode;
        return;
    }
}

std::vector<Student> RBT::search(RBTNode* node, const std::string& key) const {
    if (node == nullptr) return {};
    if (key < node->key)
        return search(node->left, key);
    else if (key > node->key)
        return search(node->right, key);
    else
        return node->students;
}

void RBT::clear(RBTNode* node) {
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

RBT::RBT() : root(nullptr) {}
RBT::~RBT() { clear(root); }

void RBT::insert(const Student& s) {
    RBTNode* newNode = new RBTNode(s.getFullName(), s);
    if (root == nullptr) {
        root = newNode;
        root->color = BLACK;
        return;
    }
    insertNode(root, nullptr, newNode);
}

std::vector<Student> RBT::search(const std::string& key) const {
    return search(root, key);
}