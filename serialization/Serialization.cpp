#include "Serialization.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <limits>
#include <utility>
#include "../structures/Buffer.h"

namespace {
constexpr std::array<char, 8> MAGIC = {'L', 'R', '3', 'B', 'I', 'N', '2', '\0'};
const std::uint32_t MAX_ITEMS = 1000000;
const std::uint32_t MAX_STRING = 16 * 1024 * 1024;

bool beginWrite(
    std::ofstream& out,
    const std::pair<std::uint32_t, std::uint32_t>& header) {

    out.write(MAGIC.data(), static_cast<std::streamsize>(MAGIC.size()));

    const std::uint32_t type = header.first;
    const std::uint32_t count = header.second;

    out.write(reinterpret_cast<const char*>(&type), sizeof(type));
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    return out.good();
}

bool beginRead(std::ifstream& in, std::uint32_t expected, std::uint32_t& count) {
    std::array<char, 8> magic{};
    std::uint32_t type = 0;

    in.read(magic.data(), static_cast<std::streamsize>(magic.size()));
    in.read(reinterpret_cast<char*>(&type), sizeof(type));
    in.read(reinterpret_cast<char*>(&count), sizeof(count));

    return in.good() && std::equal(magic.begin(), magic.end(), MAGIC.begin())
        && type == expected && count <= MAX_ITEMS;
}

bool writeString(std::ofstream& out, const std::string& value) {
    if (value.size() > MAX_STRING) return false;

    const auto size = static_cast<std::uint32_t>(value.size());

    out.write(reinterpret_cast<const char*>(&size), sizeof(size));

    if (size != 0) out.write(value.data(), size);

    return out.good();
}

bool readString(std::ifstream& in, std::string& value) {
    std::uint32_t size = 0;

    in.read(reinterpret_cast<char*>(&size), sizeof(size));

    if (!in.good() || size > MAX_STRING) return false;

    std::string result(size, '\0');

    if (size != 0) in.read(&result[0], size);

    if (!in.good()) return false;

    value.swap(result);
    return true;
}

bool writeStrings(const std::string& file, std::uint32_t type,
                  const Buffer<std::string>& values) {
    if (values.size() > MAX_ITEMS) return false;

    std::ofstream out(file, std::ios::binary);

    if (!out || !beginWrite(out, {type, static_cast<std::uint32_t>(values.size())})) {
        return false;
    }

    for (const auto& value : values) {
        if (!writeString(out, value)) return false;
    }

    out.flush();
    return out.good();
}

bool readStrings(const std::string& file, std::uint32_t type,
                 Buffer<std::string>& values) {
    std::ifstream in(file, std::ios::binary);
    std::uint32_t count = 0;

    if (!in || !beginRead(in, type, count)) return false;

    Buffer<std::string> result;
    result.reserve(count);

    for (std::uint32_t i = 0; i < count; ++i) {
        std::string value;

        if (!readString(in, value)) return false;

        result.push_back(value);
    }

    if (in.peek() != std::char_traits<char>::eof()) return false;

    values.swap(result);
    return true;
}

bool writePairs(std::ofstream& out,
                const Buffer<std::pair<std::string, std::string>>& pairs) {
    if (pairs.size() > MAX_ITEMS) return false;

    const auto count = static_cast<std::uint32_t>(pairs.size());

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (const auto& pair : pairs) {
        if (!writeString(out, pair.first) || !writeString(out, pair.second)) {
            return false;
        }
    }

    return out.good();
}

bool readPairs(std::ifstream& in,
               Buffer<std::pair<std::string, std::string>>& pairs) {
    std::uint32_t count = 0;

    in.read(reinterpret_cast<char*>(&count), sizeof(count));

    if (!in.good() || count > MAX_ITEMS) return false;

    Buffer<std::pair<std::string, std::string>> result;
    result.reserve(count);

    for (std::uint32_t i = 0; i < count; ++i) {
        std::string key;
        std::string value;

        if (!readString(in, key) || !readString(in, value)) return false;

        result.push_back(std::make_pair(key, value));
    }

    pairs.swap(result);
    return true;
}
}

bool Serialization::save(const std::string& file, const Array& data) {
    return writeStrings(file, 1, data.toArray());
}

bool Serialization::load(const std::string& file, Array& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 1, values)) return false;

    data.clear();

    for (const auto& value : values) data.push(value);

    return true;
}

bool Serialization::save(const std::string& file, const ForwardList& data) {
    return writeStrings(file, 2, data.toArray());
}

bool Serialization::load(const std::string& file, ForwardList& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 2, values)) return false;

    data.clear();

    for (const auto& value : values) data.pushTail(value);

    return true;
}

bool Serialization::save(const std::string& file, const DoublyList& data) {
    return writeStrings(file, 3, data.toArray());
}

bool Serialization::load(const std::string& file, DoublyList& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 3, values)) return false;

    data.clear();

    for (const auto& value : values) data.pushTail(value);

    return true;
}

bool Serialization::save(const std::string& file, const Queue& data) {
    return writeStrings(file, 4, data.toArray());
}

bool Serialization::load(const std::string& file, Queue& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 4, values)) return false;

    data.clear();

    for (const auto& value : values) data.push(value);

    return true;
}

bool Serialization::save(const std::string& file, const Stack& data) {
    return writeStrings(file, 5, data.toArray());
}

bool Serialization::load(const std::string& file, Stack& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 5, values)) return false;

    data.clear();

    for (std::size_t i = values.size(); i > 0; --i) {
        data.push(values[i - 1]);
    }

    return true;
}

bool Serialization::save(const std::string& file, const AVLTree& data) {
    return writeStrings(file, 6, data.toArray());
}

bool Serialization::load(const std::string& file, AVLTree& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 6, values)) return false;

    data.clear();

    for (const auto& value : values) data.insert(value);

    return true;
}

bool Serialization::save(const std::string& file, const StringSet& data) {
    return writeStrings(file, 8, data.toArray());
}

bool Serialization::load(const std::string& file, StringSet& data) {
    Buffer<std::string> values;

    if (!readStrings(file, 8, values)) return false;

    data.clear();

    for (const auto& value : values) data.add(value);

    return true;
}

bool Serialization::save(const std::string& file, const HashTable& data) {
    const auto linear = data.toArray();
    const auto doubleHash = data.toArrayDouble();

    if (linear.size() > MAX_ITEMS || doubleHash.size() > MAX_ITEMS) return false;

    std::ofstream out(file, std::ios::binary);

    if (!out || !beginWrite(out, {7, 2})) return false;

    if (!writePairs(out, linear) || !writePairs(out, doubleHash)) return false;

    out.flush();
    return out.good();
}

bool Serialization::load(const std::string& file, HashTable& data) {
    std::ifstream in(file, std::ios::binary);
    std::uint32_t unusedCount = 0;

    if (!in || !beginRead(in, 7, unusedCount) || unusedCount != 2) return false;

    Buffer<std::pair<std::string, std::string>> linear;
    Buffer<std::pair<std::string, std::string>> doubleHash;

    if (!readPairs(in, linear) || !readPairs(in, doubleHash)) return false;

    if (in.peek() != std::char_traits<char>::eof()) return false;

    data.clear();

    for (const auto& item : linear) {
        data.insertLinear(item.first, item.second);
    }

    for (const auto& item : doubleHash) {
        data.insertDouble(item.first, item.second);
    }

    return true;
}


