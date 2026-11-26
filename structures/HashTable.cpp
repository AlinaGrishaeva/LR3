#include "HashTable.h"
#include <cstddef>

namespace {
bool isPrime(int value) {
    if (value < 2) return false;
    for (int divisor = 2; divisor * divisor <= value; ++divisor) {
        if (value % divisor == 0) return false;
    }
    return true;
}
}

HashTable::HashTable(int size) {
    capacity = size < 5 ? 101 : size;
    while (!isPrime(capacity)) ++capacity;
    linearTable = new Entry[static_cast<std::size_t>(capacity)];
    doubleTable = new Entry[static_cast<std::size_t>(capacity)];

    for (int i = 0; i < capacity; i++) {
        linearTable[i].used = false;
        doubleTable[i].used = false;
    }
}

HashTable::~HashTable() {
    delete[] linearTable;
    delete[] doubleTable;
}

int HashTable::hash1(const std::string& key) const {
    unsigned int sum = 0;

    for (char raw : key) {
        const auto ch = static_cast<unsigned char>(raw);
        sum = sum * 31u + ch;
    }

    return static_cast<int>(
        sum % static_cast<unsigned int>(capacity)
    );
}

int HashTable::hash2(const std::string& key) const {
    unsigned int sum = 0;

    for (char raw : key) {
        const auto ch = static_cast<unsigned char>(raw);
        sum = sum * 17u + ch;
    }

    return 1 + static_cast<int>(
        sum % static_cast<unsigned int>(capacity - 1)
    );
}

void HashTable::insertLinear(
    const std::string &key,
    const std::string &value,
    int *probes
) {
    if (probes) *probes = 0;

    int start = hash1(key);

    for (int i = 0; i < capacity; i++) {
        int index = (start + i) % capacity;

        if (probes) (*probes)++;

        if (!linearTable[index].used ||
            linearTable[index].key == key) {

            linearTable[index].key = key;
            linearTable[index].value = value;
            linearTable[index].used = true;
            return;
        }
    }
}

bool HashTable::findLinear(
    const std::string &key,
    std::string &value,
    int *probes
) const {
    if (probes) *probes = 0;

    int start = hash1(key);

    for (int i = 0; i < capacity; i++) {
        int index = (start + i) % capacity;

        if (probes) (*probes)++;

        if (!linearTable[index].used)
            return false;

        if (linearTable[index].key == key) {
            value = linearTable[index].value;
            return true;
        }
    }

    return false;
}

void HashTable::insertDouble(
    const std::string &key,
    const std::string &value,
    int *probes
) {
    if (probes) *probes = 0;

    int start = hash1(key);
    int step = hash2(key);

    for (int i = 0; i < capacity; i++) {
        int index = (start + i * step) % capacity;

        if (probes) (*probes)++;

        if (!doubleTable[index].used ||
            doubleTable[index].key == key) {

            doubleTable[index].key = key;
            doubleTable[index].value = value;
            doubleTable[index].used = true;
            return;
        }
    }
}

bool HashTable::findDouble(
    const std::string &key,
    std::string &value,
    int *probes
) const {
    if (probes) *probes = 0;

    int start = hash1(key);
    int step = hash2(key);

    for (int i = 0; i < capacity; i++) {
        int index = (start + i * step) % capacity;

        if (probes) (*probes)++;

        if (!doubleTable[index].used)
            return false;

        if (doubleTable[index].key == key) {
            value = doubleTable[index].value;
            return true;
        }
    }

    return false;
}

Buffer<std::pair<std::string, std::string>> HashTable::toArray() const {
    Buffer<std::pair<std::string, std::string>> result;
    for (int i = 0; i < capacity; ++i) {
        if (linearTable[i].used) result.push_back({linearTable[i].key, linearTable[i].value});
    }
    return result;
}

Buffer<std::pair<std::string, std::string>> HashTable::toArrayDouble() const {
    Buffer<std::pair<std::string, std::string>> result;
    for (int i = 0; i < capacity; ++i) {
        if (doubleTable[i].used) result.push_back({doubleTable[i].key, doubleTable[i].value});
    }
    return result;
}

void HashTable::clear() {
    for (int i = 0; i < capacity; ++i) {
        linearTable[i].used = false;
        linearTable[i].key.clear();
        linearTable[i].value.clear();
        doubleTable[i].used = false;
        doubleTable[i].key.clear();
        doubleTable[i].value.clear();
    }
}
