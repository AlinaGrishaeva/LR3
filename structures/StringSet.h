#ifndef STRING_SET_H
#define STRING_SET_H

#include <string>
#include "Buffer.h"
#include <utility>
#include <ostream>

class StringSet {
private:
    struct Slot {
        std::string value;
        int state;
    };

    Slot* table;
    int capacity;
    int count;

    [[nodiscard]] int hashValue(const std::string& value) const;
    void rehash();

public:
    StringSet(int size = 101);
    ~StringSet();

    StringSet(const StringSet&) = delete;
    StringSet& operator=(const StringSet&) = delete;

    void add(const std::string& value);
    void remove(const std::string& value);
    [[nodiscard]] bool contains(const std::string& value) const;

    [[nodiscard]] int size() const;
    void save(std::ostream& output) const;
    [[nodiscard]] Buffer<std::string> toArray() const;
    void clear();
};

#endif
