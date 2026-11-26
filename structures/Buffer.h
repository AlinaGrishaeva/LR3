#pragma once

#include <cstddef>
#include <initializer_list>
#include <utility>

// Простая динамическая последовательность на обычном массиве.
// Собственный контейнер на динамическом массиве.
template <typename T>
class Buffer {
private:
    T* items;
    std::size_t count;
    std::size_t capacity;

    void grow(std::size_t newCapacity) {
        T* newItems = new T[newCapacity];
        for (std::size_t i = 0; i < count; ++i) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
        capacity = newCapacity;
    }

public:
    Buffer() : items(nullptr), count(0), capacity(0) {}

    Buffer(std::initializer_list<T> values) : Buffer() {
        reserve(values.size());
        for (const T& value : values) push_back(value);
    }

    Buffer(const Buffer& other) : Buffer() {
        reserve(other.count);
        for (std::size_t i = 0; i < other.count; ++i) push_back(other.items[i]);
    }

    Buffer(Buffer&& other) noexcept
        : items(other.items), count(other.count), capacity(other.capacity) {
        other.items = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            Buffer copy(other);
            swap(copy);
        }
        return *this;
    }

    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] items;
            items = other.items;
            count = other.count;
            capacity = other.capacity;
            other.items = nullptr;
            other.count = 0;
            other.capacity = 0;
        }
        return *this;
    }

    ~Buffer() { delete[] items; }

    void reserve(std::size_t needed) {
        if (needed > capacity) grow(needed);
    }

    void push_back(const T& value) {
        if (count == capacity) grow(capacity == 0 ? 4 : capacity * 2);
        items[count++] = value;
    }

    [[nodiscard]] std::size_t size() const { return count; }
    [[nodiscard]] bool empty() const { return count == 0; }

    T& operator[](std::size_t index) { return items[index]; }
    const T& operator[](std::size_t index) const { return items[index]; }

    T* begin() { return items; }
    T* end() { return count == 0 ? items : items + count; }
    [[nodiscard]] const T* begin() const { return items; }
    [[nodiscard]] const T* end() const { return count == 0 ? items : items + count; }

    void clear() { count = 0; }

    void swap(Buffer& other) noexcept {
        std::swap(items, other.items);
        std::swap(count, other.count);
        std::swap(capacity, other.capacity);
    }

    bool operator==(const Buffer& other) const {
        if (count != other.count) return false;
        for (std::size_t i = 0; i < count; ++i) {
            if (!(items[i] == other.items[i])) return false;
        }
        return true;
    }

    bool operator!=(const Buffer& other) const { return !(*this == other); }
};
