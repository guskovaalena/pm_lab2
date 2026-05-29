/**
 * \file Student.cpp
 * \brief Реализация методов класса Student и перегруженных операторов.
 */

#include "Student.h"
#include <iomanip>

/**
 * \brief Конструктор по умолчанию.
 * \details Инициализирует все поля пустыми значениями.
 */
Student::Student() {
    fullName = "";
    faculty = "";
    groupNumber = 0;
    averageScore = 0.0;
}

/**
 * \brief Конструктор с параметрами.
 * \param name ФИО студента.
 * \param fac Факультет.
 * \param group Номер группы.
 * \param score Средний балл.
 */
Student::Student(const std::string& name, const std::string& fac, int group, double score) {
    fullName = name;
    faculty = fac;
    groupNumber = group;
    averageScore = score;
}

// Геттеры
std::string Student::getFullName() const {
    return fullName;
}

std::string Student::getFaculty() const {
    return faculty;
}

int Student::getGroupNumber() const {
    return groupNumber;
}

double Student::getAverageScore() const {
    return averageScore;
}

// Сеттеры
void Student::setFullName(const std::string& name) {
    fullName = name;
}

void Student::setFaculty(const std::string& fac) {
    faculty = fac;
}

void Student::setGroupNumber(int group) {
    groupNumber = group;
}

void Student::setAverageScore(double score) {
    averageScore = score;
}

/**
 * \brief Оператор "меньше".
 * \details Сравнение выполняется в порядке: средний балл (чем выше, тем "меньше"),
 * затем ФИО, затем факультет.
 * \param other Другой студент.
 * \return true, если текущий студент должен идти раньше other при сортировке.
 */
bool Student::operator<(const Student& other) const {
    if (averageScore != other.averageScore)
        return averageScore > other.averageScore;
    if (fullName != other.fullName)
        return fullName < other.fullName;
    return faculty < other.faculty;
}

/**
 * \brief Оператор "больше".
 * \details Реализован с помощью оператора меньше
 * \param other Другой студент.
 * \return true, если текущий студент должен идти позже other при сортировке.
 */
bool Student::operator>(const Student& other) const {
    return other < *this;
}

/**
 * \brief Оператор "больше или равно".
 * \details Реализован с помощью оператора меньше
 * \param other Другой студент.
 * \return true, если текущий студент не должен идти раньше other при сортировке.
 */
bool Student::operator<=(const Student& other) const {
    return !(other < *this);
}

/**
 * \brief Оператор "меньше или равно".
 * \details Реализован с помощью оператора меньше
 * \param other Другой студент.
 * \return true, если текущий студент не должен идти позже other при сортировке.
 */
bool Student::operator>=(const Student& other) const {
    return !(*this < other);
}

/**
 * \brief Оператор равенства.
 * \param other Другой студент.
 * \return true, если все поля совпадают.
 */
bool Student::operator==(const Student& other) const {
    return fullName == other.fullName &&
           faculty == other.faculty &&
           groupNumber == other.groupNumber &&
           averageScore == other.averageScore;
}

/**
 * \brief Оператор неравенства.
 * \param other Другой студент.
 * \return true, если не все поля совпадают или не совпадают вообще.
 */
bool Student::operator!=(const Student& other) const {
    return !(*this == other);
}

/**
 * \brief Оператор вывода в поток.
 * \param os Поток вывода.
 * \param s Студент.
 * \return Ссылка на поток.
 * \details Формат: ФИО, факультет, группа, балл (с двумя знаками после запятой).
 */
std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << s.fullName << ", "
       << s.faculty << ", "
       << s.groupNumber << ", "
       << std::fixed << std::setprecision(2) << s.averageScore;
    return os;
}