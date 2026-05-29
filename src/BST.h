#ifndef BST_H
#define BST_H

#include <vector>
#include <string>
#include "Student.h"

/**
 * \brief Узел бинарного дерева поиска.
 */
struct BSTNode {
    std::string key;               ///< Ключ (ФИО)
    std::vector<Student> students; ///< Студенты с этим ключом
    BSTNode* left;
    BSTNode* right;
    
    /**
     * \brief Конструктор узла.
     * \param k Ключ.
     * \param s Студент (добавляется в вектор).
     */
    BSTNode(const std::string& k, const Student& s);
};

/**
 * \brief Класс бинарного дерева поиска.
 * \details Хранит студентов, сгруппированных по ключу (ФИО). 
 * Допускает дубликаты ключей – они помещаются в вектор узла.
 */
class BST {
private:
    BSTNode* root;
    
    void insert(BSTNode*& node, const Student& s);
    std::vector<Student> search(BSTNode* node, const std::string& key) const;
    void clear(BSTNode* node);
public:
    BST();
    ~BST();
    
    /**
     * \brief Вставка студента в дерево.
     * \param s Студент.
     */
    void insert(const Student& s);
    
    /**
     * \brief Поиск всех студентов с указанным ключом.
     * \param key Искомое ФИО.
     * \return Вектор найденных студентов.
     */
    std::vector<Student> search(const std::string& key) const;
};

#endif