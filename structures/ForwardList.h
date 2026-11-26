#pragma once
#include <string>
#include <utility>
#include "Buffer.h"
#include <utility>
#include <ostream>
class ForwardList  {
    struct Node  {
        std::string value;
        Node* next = nullptr;
        explicit Node(std::string v, Node* n = nullptr) : value(std::move(v)), next(n) {}
    }
    ;
    Node* head = nullptr;
    public:
    ForwardList()=default;
    ~ForwardList();
    ForwardList(const ForwardList&)=delete;
    ForwardList& operator=(const ForwardList&)=delete;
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
    [[nodiscard]] Buffer<std::string> toArray() const;
    void clear();
}
;
