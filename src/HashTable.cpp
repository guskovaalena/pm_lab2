#include "HashTable.h"

size_t HashTable::hash(const std::string& key) const {
    size_t h = 0;
    for (char c : key) {
        h = (h * 31 + c) % bucketCount;
    }
    return h;
}

HashTable::HashTable(size_t buckets) : bucketCount(buckets), collisions(0) {
    table.resize(bucketCount);
}

void HashTable::insert(const Student& s) {
    size_t idx = hash(s.getFullName());
    if (!table[idx].empty()) {
        collisions++;
    }
    table[idx].push_back(s);
}

std::vector<Student> HashTable::search(const std::string& key) const {
    size_t idx = hash(key);
    std::vector<Student> result;
    for (const auto& s : table[idx]) {
        if (s.getFullName() == key)
            result.push_back(s);
    }
    return result;
}