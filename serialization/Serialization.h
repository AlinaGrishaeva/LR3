#pragma once
#include <string>
#include "../structures/Buffer.h"
#include <utility>
#include "Array.h"
#include "ForwardList.h"
#include "DoublyList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "StringSet.h"

class Serialization {
public:
    static bool save(const std::string& file, const Array& data);
    static bool load(const std::string& file, Array& data);
    static bool save(const std::string& file, const ForwardList& data);
    static bool load(const std::string& file, ForwardList& data);
    static bool save(const std::string& file, const DoublyList& data);
    static bool load(const std::string& file, DoublyList& data);
    static bool save(const std::string& file, const Queue& data);
    static bool load(const std::string& file, Queue& data);
    static bool save(const std::string& file, const Stack& data);
    static bool load(const std::string& file, Stack& data);
    static bool save(const std::string& file, const AVLTree& data);
    static bool load(const std::string& file, AVLTree& data);
    static bool save(const std::string& file, const HashTable& data);
    static bool load(const std::string& file, HashTable& data);
    static bool save(const std::string& file, const StringSet& data);
    static bool load(const std::string& file, StringSet& data);
};
