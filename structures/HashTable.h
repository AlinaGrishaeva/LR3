#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <string>
#include "Buffer.h"
#include <utility>

class HashTable {
private:
    struct Entry {
        std::string key;
        std::string value;
        bool used;
    };

    Entry *linearTable;
    Entry *doubleTable;
    int capacity;

    [[nodiscard]] int hash1(const std::string &key) const;
    [[nodiscard]] int hash2(const std::string &key) const;

public:
    HashTable(int size = 101);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insertLinear(const std::string &key,
                      const std::string &value,
                      int *probes = nullptr);

    bool findLinear(const std::string &key,
                    std::string &value,
                    int *probes = nullptr) const;

    void insertDouble(const std::string &key,
                      const std::string &value,
                      int *probes = nullptr);

    bool findDouble(const std::string &key,
                    std::string &value,
                    int *probes = nullptr) const;
    [[nodiscard]] Buffer<std::pair<std::string, std::string>> toArray() const;
    [[nodiscard]] Buffer<std::pair<std::string, std::string>> toArrayDouble() const;
    void clear();
};
#endif
