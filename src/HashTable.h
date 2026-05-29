#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <list>
#include <string>
#include "Student.h"

/**
 * \brief Хэш-таблица с разрешением коллизий методом цепочек.
 */
class HashTable {
private:
    std::vector<std::list<Student>> table;
    size_t bucketCount;
    size_t collisions;   ///< Счётчик коллизий (сколько раз при вставке бакет уже был непуст)
    
    /**
     * \brief Хэш-функция для строки.
     * \param key Строка (ФИО).
     * \return Индекс в массиве бакетов.
     */
    size_t hash(const std::string& key) const;
    
public:
    /**
     * \brief Конструктор.
     * \param buckets Количество бакетов (рекомендуется простое число).
     */
    HashTable(size_t buckets = 2000003);
    
    /**
     * \brief Вставка студента в таблицу.
     * \param s Студент.
     */
    void insert(const Student& s);
    
    /**
     * \brief Поиск всех студентов с заданным ключом.
     * \param key Искомое ФИО.
     * \return Вектор найденных студентов.
     */
    std::vector<Student> search(const std::string& key) const;
    
    /**
     * \brief Возвращает количество коллизий.
     */
    size_t getCollisions() const { return collisions; }
    
    /**
     * \brief Сброс счётчика коллизий (для повторного использования).
     */
    void resetCollisions() { collisions = 0; }
};

#endif