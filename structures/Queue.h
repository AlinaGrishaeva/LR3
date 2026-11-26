#pragma once
#include <string>
#include <utility>
#include "Buffer.h"
#include <utility>
#include <ostream>
class Queue  {
    struct Node  {
        std::string value;
        Node* next = nullptr;
        explicit Node(std::string v) : value(std::move(v)) {}
    }
    ;
    Node* head = nullptr;
    Node* tail = nullptr;
    public:
    Queue()=default;
    ~Queue();
    Queue(const Queue&)=delete;
    Queue& operator=(const Queue&)=delete;
    void push(const std::string& value);
    bool pop(std::string& value);
    bool get(std::string& value) const;
    void print(std::ostream& out) const;
    [[nodiscard]] Buffer<std::string> toArray() const;
    void clear();
}
;
