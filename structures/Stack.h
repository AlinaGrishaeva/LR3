#pragma once
#include <string>
#include <utility>
#include "Buffer.h"
#include <utility>
#include <ostream>
class Stack  {
    struct Node  {
        std::string value;
        Node* next;
        Node(std::string v, Node* n) : value(std::move(v)), next(n) {}
    }
    ;
    Node* top = nullptr;
    public:
    Stack()=default;
    ~Stack();
    Stack(const Stack&)=delete;
    Stack& operator=(const Stack&)=delete;
    void push(const std::string& value);
    bool pop(std::string& value);
    bool get(std::string& value) const;
    void print(std::ostream& out) const;
    [[nodiscard]] Buffer<std::string> toArray() const;
    void clear();
}
;
