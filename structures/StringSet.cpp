#include "StringSet.h"
#include <cstddef>

StringSet::StringSet(int size) {
    capacity = (size < 5) ? 101 : size;
    count = 0;

    table = new Slot[static_cast<std::size_t>(capacity)];

    for (int i = 0; i < capacity; i++) {
        table[i].state = 0;
    }
}

StringSet::~StringSet() {
    delete[] table;
}

int StringSet::hashValue(const std::string& value) const {
    unsigned int hash = 0;

    for (char raw : value) {
        const auto ch = static_cast<unsigned char>(raw);
        hash = (hash * 31u + ch) % static_cast<unsigned int>(capacity);
    }

    return static_cast<int>(hash);
}

void StringSet::rehash() {
    Slot* oldTable = table;
    int oldCapacity = capacity;

    capacity = capacity * 2 + 1;
    table = new Slot[static_cast<std::size_t>(capacity)];

    count = 0;

    for (int i = 0; i < capacity; i++) {
        table[i].state = 0;
    }

    for (int i = 0; i < oldCapacity; i++) {
        if (oldTable[i].state == 1) {
            add(oldTable[i].value);
        }
    }

    delete[] oldTable;
}

void StringSet::add(const std::string& value) {
    if (contains(value)) {
        return;
    }

    if ((count + 1) * 10 >= capacity * 7) {
        rehash();
    }

    int start = hashValue(value);
    int firstDeleted = -1;

    for (int i = 0; i < capacity; i++) {
        int current = (start + i) % capacity;

        if (table[current].state == 2 &&
            firstDeleted == -1) {
            firstDeleted = current;
        }

        if (table[current].state == 0) {
            if (firstDeleted != -1) {
                current = firstDeleted;
            }

            table[current].value = value;
            table[current].state = 1;
            count++;

            return;
        }
    }

}

void StringSet::remove(const std::string& value) {
    int start = hashValue(value);

    for (int i = 0; i < capacity; i++) {
        int current = (start + i) % capacity;

        if (table[current].state == 0) {
            return;
        }

        if (table[current].state == 1 &&
            table[current].value == value) {

            table[current].state = 2;
            count--;

            return;
        }
    }
}

bool StringSet::contains(const std::string& value) const {
    int start = hashValue(value);

    for (int i = 0; i < capacity; i++) {
        int current = (start + i) % capacity;

        if (table[current].state == 0) {
            return false;
        }

        if (table[current].state == 1 &&
            table[current].value == value) {
            return true;
        }
    }

    return false;
}

int StringSet::size() const {
    return count;
}

void StringSet::save(std::ostream& output) const {
    for (int i = 0; i < capacity; i++) {
        if (table[i].state == 1) {
            output << table[i].value << "\n";
        }
    }
}

Buffer<std::string> StringSet::toArray() const {
    Buffer<std::string> result;
    for (int i = 0; i < capacity; ++i) if (table[i].state == 1) result.push_back(table[i].value);
    return result;
}

void StringSet::clear() {
    for (int i = 0; i < capacity; ++i) { table[i].state = 0; table[i].value.clear(); }
    count = 0;
}
