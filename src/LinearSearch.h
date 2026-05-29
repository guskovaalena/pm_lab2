#ifndef LINEAR_SEARCH_H
#define LINEAR_SEARCH_H

#include <vector>
#include <string>
#include "Student.h"

/**
 * \brief Выполняет линейный поиск всех студентов с заданным ФИО.
 * \param data Вектор студентов, в котором производится поиск.
 * \param key Искомое ФИО.
 * \return Вектор найденных студентов (может быть пустым).
 */
std::vector<Student> linearSearch(const std::vector<Student>& data, const std::string& key);

#endif