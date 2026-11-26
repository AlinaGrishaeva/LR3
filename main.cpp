#include <iostream>
#include <string>

#include "structures/Array.h"
#include "structures/ForwardList.h"
#include "structures/DoublyList.h"
#include "structures/Queue.h"
#include "structures/Stack.h"
#include "structures/HashTable.h"
#include "structures/AVLTree.h"
#include "structures/StringSet.h"
#include "serialization/Serialization.h"

int main() {
    Array array;
    array.push("Apple");
    array.push("Banana");

    ForwardList forward;
    forward.pushTail("One");
    forward.pushTail("Two");

    DoublyList doubly;
    doubly.pushTail("Red");
    doubly.pushTail("Blue");

    Queue queue;
    queue.push("First");
    queue.push("Second");

    Stack stack;
    stack.push("Bottom");
    stack.push("Top");

    HashTable hash;
    hash.insertLinear("name", "Alice");
    hash.insertDouble("city", "Tomsk");

    AVLTree tree;
    tree.insert("Pear");
    tree.insert("Apple");
    tree.insert("Orange");

    StringSet set;
    set.add("C++");
    set.add("OOP");

    std::cout << "Array:";
    array.print(std::cout);
    std::cout << "\nForwardList:";
    forward.print(std::cout);
    std::cout << "\nDoublyList:";
    doubly.print(std::cout);
    std::cout << "\nQueue:";
    queue.print(std::cout);
    std::cout << "\nStack:";
    stack.print(std::cout);
    std::cout << "\nAVLTree:";
    tree.print(std::cout);
    std::cout << "\nStringSet size: " << set.size();

    std::string value;
    if (hash.findLinear("name", value)) {
        std::cout << "\nHashTable (linear): name = " << value;
    }
    if (hash.findDouble("city", value)) {
        std::cout << "\nHashTable (double): city = " << value;
    }

    std::cout << "\n\nBinary serialization:\n";
    std::cout << "Array: " << (Serialization::save("array.bin", array) ? "saved" : "error") << '\n';
    std::cout << "ForwardList: " << (Serialization::save("forward_list.bin", forward) ? "saved" : "error") << '\n';
    std::cout << "DoublyList: " << (Serialization::save("doubly_list.bin", doubly) ? "saved" : "error") << '\n';
    std::cout << "Queue: " << (Serialization::save("queue.bin", queue) ? "saved" : "error") << '\n';
    std::cout << "Stack: " << (Serialization::save("stack.bin", stack) ? "saved" : "error") << '\n';
    std::cout << "HashTable: " << (Serialization::save("hash_table.bin", hash) ? "saved" : "error") << '\n';
    std::cout << "AVLTree: " << (Serialization::save("avl_tree.bin", tree) ? "saved" : "error") << '\n';
    std::cout << "StringSet: " << (Serialization::save("string_set.bin", set) ? "saved" : "error") << '\n';

    Array restoredArray;
    if (Serialization::load("array.bin", restoredArray)) {
        std::cout << "Restored array:";
        restoredArray.print(std::cout);
        std::cout << '\n';
    }

    return 0;
}
