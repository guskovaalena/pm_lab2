#include "LinearSearch.h"

std::vector<Student> linearSearch(const std::vector<Student>& data, const std::string& key) {
    std::vector<Student> result;
    for (const auto& s : data) {
        if (s.getFullName() == key)
            result.push_back(s);
    }
    return result;
}