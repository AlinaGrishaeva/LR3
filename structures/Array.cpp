#include "Array.h"
#include <cstddef>

Array::~Array() { 
	delete[] items; 
}

void Array::grow() {
    int newCapacity = capacity == 0 ? 4 : capacity * 2;
    auto* next = new std::string[static_cast<std::size_t>(newCapacity)];
    for (int i = 0; i < count; ++i) next[i] = items[i];
    delete[] items;
    items = next;
    capacity = newCapacity;
}

void Array::push(const std::string& value) {
    if (count == capacity) grow();
    items[count++] = value;
}

bool Array::insert(int index, const std::string& value) {
    if (index < 0 || index > count) return false;
    if (count == capacity) grow();
    for (int i = count; i > index; --i) items[i] = items[i - 1];
    items[index] = value;
    ++count;
    return true;
}

bool Array::remove(int index) {
    if (index < 0 || index >= count) return false;
    for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
    --count;
    return true;
}

bool Array::get(int index, std::string& value) const {
    if (index < 0 || index >= count) return false;
    value = items[index];
    return true;
}

bool Array::set(int index, const std::string& value) {
    if (index < 0 || index >= count) return false;
    items[index] = value;
    return true;
}

int Array::length() const { return count; }

void Array::print(std::ostream& out) const {
    for (int i = 0; i < count; ++i) out << " " << items[i];
}

Buffer<std::string> Array::toArray() const {
    Buffer<std::string> result;
    for (int i = 0; i < count; ++i) result.push_back(items[i]);
    return result;
}

void Array::clear() { count = 0; }
