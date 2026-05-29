#ifndef RBT_H
#define RBT_H

#include <vector>
#include <string>
#include "Student.h"

enum Color { RED, BLACK };

/**
 * \brief Узел красно-чёрного дерева.
 */
struct RBTNode {
    std::string key;
    std::vector<Student> students;
    RBTNode* left;
    RBTNode* right;
    RBTNode* parent;
    Color color;
    
    RBTNode(const std::string& k, const Student& s);
};

/**
 * \brief Класс красно-чёрного дерева (самобалансирующееся).
 * \details Поддерживает дубликаты ключей: студенты с одинаковым ключом
 * хранятся в векторе узла.
 */
class RBT {
private:
    RBTNode* root;
    
    void rotateLeft(RBTNode* x);
    void rotateRight(RBTNode* x);
    void fixInsert(RBTNode* z);
    void insertNode(RBTNode*& root, RBTNode* parent, RBTNode* newNode);
    std::vector<Student> search(RBTNode* node, const std::string& key) const;
    void clear(RBTNode* node);
    
public:
    RBT();
    ~RBT();
    
    void insert(const Student& s);
    std::vector<Student> search(const std::string& key) const;
};

#endif