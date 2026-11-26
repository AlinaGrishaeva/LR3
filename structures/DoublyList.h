#pragma once
#include <string>
#include <utility>
#include "Buffer.h"
#include <utility>
#include <ostream>
class DoublyList  {
    struct Node  {
        std::string value;
        Node* prev = nullptr;
        Node* next = nullptr;
        explicit Node(std::string v) : value(std::move(v)) {}
    }
    ;
    Node* head = nullptr;
    Node* tail = nullptr;
    [[nodiscard]] Node* findNode(const std::string& value) const;
    void eraseNode(Node* p);
    public:
    DoublyList()=default;
    ~DoublyList();
    DoublyList(const DoublyList&)=delete;
    DoublyList& operator=(const DoublyList&)=delete;
    void pushHead(const std::string& value);
    void pushTail(const std::string& value);
    bool insertBefore(const std::string& target,const std::string& value);
    bool insertAfter(const std::string& target,const std::string& value);
    bool delHead();
    bool delTail();
    bool delBefore(const std::string& target);
    bool delAfter(const std::string& target);
    bool remove(const std::string& value);
    [[nodiscard]] bool find(const std::string& value) const;
    bool getHead(std::string& value) const;
    bool getTail(std::string& value) const;
    void print(std::ostream& out) const;
    void printReverse(std::ostream& out) const;
    [[nodiscard]] Buffer<std::string> toArray() const;
    void clear();
}
;
