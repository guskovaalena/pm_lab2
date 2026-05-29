#ifndef STUDENT_H
#define STUDENT_H

/**
 * \brief Класс, представляющий студента.
 *
 * \details Содержит ФИО, факультет, номер группы и средний балл.
 */
#include <string>
#include <ostream>

class Student {
private:
    std::string fullName; ///< ФИО студента
    std::string faculty; ///< Факультет
    int groupNumber;  ///< Номер группы
    double averageScore;  ///< Средний балл за последний семестр

public:
    /// Конструктор по умолчанию.
    Student();
    /**
     * \brief Конструктор с параметрами.
     * \param name ФИО
     * \param fac Факультет
     * \param group Номер группы
     * \param score Средний балл
     */
    Student(const std::string& name, const std::string& fac, int group, double score);
    /// Деструктор.
    ~Student() = default;

    /// Геттер для ФИО.
    std::string getFullName() const;
    /// Геттер для факультета.
    std::string getFaculty() const;
    /// Геттер для номера группы.
    int getGroupNumber() const;
    /// Геттер для среднего балла.
    double getAverageScore() const;

    /// Сеттер для ФИО.
    void setFullName(const std::string& name);
    /// Сеттер для факультета.
    void setFaculty(const std::string& fac);
     /// Сеттер для номера группы.
    void setGroupNumber(int group);
     /// Сеттер для среднего балла.
    void setAverageScore(double score);

    /**
     * \brief Оператор меньше.
     * \param other Другой студент.
     * \return true, если this должен идти раньше other при сортировке.
     */
    bool operator<(const Student& other) const;
    /// Оператор больше.
    bool operator>(const Student& other) const;
    /// Оператор меньше или равно.
    bool operator<=(const Student& other) const;
    /// Оператор больше или равно.
    bool operator>=(const Student& other) const;
    /// Оператор двойное равно
    bool operator==(const Student& other) const;
    /// Оператор неравно
    bool operator!=(const Student& other) const;

    /// Оператор вывода в поток.
    friend std::ostream& operator<<(std::ostream& os, const Student& s);
};

#endif