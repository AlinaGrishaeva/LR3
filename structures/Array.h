#pragma once
#include <string>
#include "Buffer.h"
#include <utility>
#include <ostream>

class Array {
private:
    std::string* items = nullptr;
    int count = 0;
    int capacity = 0;
    void grow();
public:
    Array() = default;
    ~Array();
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    void push(const std::string& value);
    bool insert(int index, const std::string& value);
    bool remove(int index);
    bool get(int index, std::string& value) const;
    bool set(int index, const std::string& value);
    [[nodiscard]] int length() const;
    void clear();
    void print(std::ostream& out) const;
    [[nodiscard]] Buffer<std::string> toArray() const;
};
