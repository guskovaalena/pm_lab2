/**
 * \file main.cpp
 * \brief Главный модуль программы для сравнения алгоритмов поиска.
 * 
 * Выполняет замер времени поиска студентов по ФИО с использованием:
 * - линейного поиска,
 * - бинарного дерева поиска (BST),
 * - красно-чёрного дерева (RBT),
 * - хэш-таблицы,
 * - std::multimap.
 * 
 * Результаты сохраняются в timing_data.csv и collisions_data.csv,
 * найденные записи – в папку results.
 */
#include <iostream>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>
#include "Student.h"
#include "Timer.h"
#include "LinearSearch.h"
#include "BST.h"
#include "RBT.h"
#include "HashTable.h"

namespace fs = std::filesystem;

/**
 * \brief Чтение данных студентов из CSV-файла.
 * \param filename Путь к CSV-файлу.
 * \return Вектор объектов Student.
 */
std::vector<Student> readStudentsFromCSV(const std::string& filename) {
    std::vector<Student> students;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return students;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string fullName, faculty, groupStr, scoreStr;
        std::getline(ss, fullName, ',');
        std::getline(ss, faculty, ',');
        std::getline(ss, groupStr, ',');
        std::getline(ss, scoreStr, ',');
        int group = std::stoi(groupStr);
        double score = std::stod(scoreStr);
        students.emplace_back(fullName, faculty, group, score);
    }
    return students;
}

/**
 * \brief Запись вектора студентов в CSV-файл.
 * \param students Вектор студентов.
 * \param filename Имя выходного файла.
 */
void writeStudentsToCSV(const std::vector<Student>& students, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не удалось создать файл: " << filename << std::endl;
        return;
    }
    for (const auto& s : students) {
        file << s << std::endl;
    }
}

/**
 * \brief Точка входа в программу.
 * 
 * Алгоритм работы:
 * 1. Определяет папки data, results.
 * 2. Создаёт файлы timing_data.csv и collisions_data.csv.
 * 3. Для каждого CSV-файла в data:
 *    - Загружает студентов.
 *    - Выбирает 10 уникальных ключей (ФИО) для поиска.
 *    - Для каждого метода поиска:
 *      - Строит структуру данных (если нужно).
 *      - Выполняет поиск по всем ключам, собирает найденных студентов.
 *      - Сохраняет результат в папку results.
 *      - Замеряет время выполнения поиска.
 *      - Записывает время и (для хэш-таблицы) коллизии в CSV.
 * 4. Выводит итоговые сообщения.
 * 
 * \return 0 при успешном завершении, 1 при ошибке.
 */
int main() {
    // Пути к папкам
    fs::path dataDir = fs::current_path().parent_path() / "data";
    if (!fs::exists(dataDir)) {
        std::cerr << "Папка data не найдена" << std::endl;
        return 1;
    }
    fs::path resultsDir = fs::current_path().parent_path() / "results";
    if (!fs::exists(resultsDir)) fs::create_directory(resultsDir);

    // Файлы для записи результатов замеров и коллизий
    fs::path timingFile = fs::current_path().parent_path() / "timing_data.csv";
    std::ofstream timingOut(timingFile.string());
    if (!timingOut.is_open()) {
        std::cerr << "Не удалось создать timing_data.csv" << std::endl;
        return 1;
    }
    timingOut << "size,method,time_ms\n";

    fs::path collisionsFile = fs::current_path().parent_path() / "collisions_data.csv";
    std::ofstream collOut(collisionsFile.string());
    if (collOut.is_open()) collOut << "size,collisions\n";

    // Собираем все CSV-файлы из data
    std::vector<fs::path> csvFiles;
    for (const auto& entry : fs::directory_iterator(dataDir)) {
        if (entry.path().extension() == ".csv")
            csvFiles.push_back(entry.path());
    }

    // Обработка каждого файла
    for (const auto& csvPath : csvFiles) {
        std::vector<Student> students = readStudentsFromCSV(csvPath.string());
        if (students.empty()) continue;
        size_t size = students.size();
        std::cout << "Обработка " << csvPath.filename() << " (" << size << " записей)\n";

        // Выбираем 10 различных ключей (первые 10 уникальных ФИО)
        std::vector<std::string> searchKeys;
        for (size_t i = 0; i < students.size() && searchKeys.size() < 10; ++i) {
            const std::string& name = students[i].getFullName();
            if (std::find(searchKeys.begin(), searchKeys.end(), name) == searchKeys.end())
                searchKeys.push_back(name);
        }
        if (searchKeys.empty()) searchKeys = {"Unknown"};

        // 1. Линейный поиск
        {
            // Собираем всех найденных студентов
            std::vector<Student> allFound;
            for (const auto& key : searchKeys) {
                auto found = linearSearch(students, key);
                allFound.insert(allFound.end(), found.begin(), found.end());
            }
            std::string outName = csvPath.stem().string() + "_search_Linear.csv";
            writeStudentsToCSV(allFound, (resultsDir / outName).string());

            Timer t;
            for (const auto& key : searchKeys)
                linearSearch(students, key);
            timingOut << size << ",Linear," << t.elapsed() << "\n";
        }

        // 2. BST
        {
            BST tree;
            for (const auto& s : students) tree.insert(s);

            std::vector<Student> allFound;
            for (const auto& key : searchKeys) {
                auto found = tree.search(key);
                allFound.insert(allFound.end(), found.begin(), found.end());
            }
            std::string outName = csvPath.stem().string() + "_search_BST.csv";
            writeStudentsToCSV(allFound, (resultsDir / outName).string());

            Timer t;
            for (const auto& key : searchKeys) tree.search(key);
            timingOut << size << ",BST," << t.elapsed() << "\n";
        }

        // 3. RBT
        {
            RBT tree;
            for (const auto& s : students) tree.insert(s);

            std::vector<Student> allFound;
            for (const auto& key : searchKeys) {
                auto found = tree.search(key);
                allFound.insert(allFound.end(), found.begin(), found.end());
            }
            std::string outName = csvPath.stem().string() + "_search_RBT.csv";
            writeStudentsToCSV(allFound, (resultsDir / outName).string());

            Timer t;
            for (const auto& key : searchKeys) tree.search(key);
            timingOut << size << ",RBT," << t.elapsed() << "\n";
        }

        // 4. Хэш-таблица + подсчёт коллизий
        {
            HashTable ht(2000003);  // простое число бакетов
            for (const auto& s : students) ht.insert(s);
            size_t coll = ht.getCollisions();
            std::cout << "Коллизий для размера " << size << ": " << coll << "\n";
            if (collOut.is_open()) collOut << size << "," << coll << "\n";

            std::vector<Student> allFound;
            for (const auto& key : searchKeys) {
                auto found = ht.search(key);
                allFound.insert(allFound.end(), found.begin(), found.end());
            }
            std::string outName = csvPath.stem().string() + "_search_HashTable.csv";
            writeStudentsToCSV(allFound, (resultsDir / outName).string());

            Timer t;
            for (const auto& key : searchKeys) ht.search(key);
            timingOut << size << ",HashTable," << t.elapsed() << "\n";
        }

        // 5. std::multimap
        {
            std::multimap<std::string, Student> mmap;
            for (const auto& s : students) mmap.insert({s.getFullName(), s});

            std::vector<Student> allFound;
            for (const auto& key : searchKeys) {
                auto range = mmap.equal_range(key);
                for (auto it = range.first; it != range.second; ++it)
                    allFound.push_back(it->second);
            }
            std::string outName = csvPath.stem().string() + "_search_MultiMap.csv";
            writeStudentsToCSV(allFound, (resultsDir / outName).string());

            Timer t;
            for (const auto& key : searchKeys) {
                auto range = mmap.equal_range(key);
                for (auto it = range.first; it != range.second; ++it) {}
            }
            timingOut << size << ",MultiMap," << t.elapsed() << "\n";
        }

        std::cout << std::endl;
    }

    timingOut.close();
    collOut.close();
    std::cout << "Результаты замеров сохранены в " << timingFile << std::endl;
    std::cout << "Данные о коллизиях сохранены в " << collisionsFile << std::endl;
    return 0;
}