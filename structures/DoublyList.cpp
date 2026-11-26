#include "DoublyList.h"
DoublyList::~DoublyList() {
    while(delHead())  {
    }
}
DoublyList::Node* DoublyList::findNode(const std::string& v) const  {
    for(Node* p=head;p;p=p->next)if(p->value==v)return p;
    return nullptr;
}
void DoublyList::pushHead(const std::string& v) {
    Node* p=new Node(v);
    p->next=head;
    if(head)head->prev=p;
    else tail=p;
    head=p;
}
void DoublyList::pushTail(const std::string& v) {
    Node* p=new Node(v);
    p->prev=tail;
    if(tail)tail->next=p;
    else head=p;
    tail=p;
}
bool DoublyList::insertBefore(const std::string& t,const std::string& v) { // NOLINT(bugprone-easily-swappable-parameters)
    Node* p=findNode(t);
    if(!p)return false;
    if(p==head) {
        pushHead(v);
        return true;
    }
    Node* q=new Node(v);
    q->prev=p->prev;
    q->next=p;
    p->prev->next=q;
    p->prev=q;
    return true;
}
bool DoublyList::insertAfter(const std::string& t,const std::string& v) { // NOLINT(bugprone-easily-swappable-parameters)
    Node* p=findNode(t);
    if(!p)return false;
    if(p==tail) {
        pushTail(v);
        return true;
    }
    Node* q=new Node(v);
    q->prev=p;
    q->next=p->next;
    p->next->prev=q;
    p->next=q;
    return true;
}
void DoublyList::eraseNode(Node* p) {
    if(p->prev)p->prev->next=p->next;
    else head=p->next;
    if(p->next)p->next->prev=p->prev;
    else tail=p->prev;
    delete p;
}
bool DoublyList::delHead() {
    if (!head) return false;
    Node* oldHead = head;
    head = oldHead->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete oldHead;
    return true;
}
bool DoublyList::delTail() {
    if (!tail) return false;
    Node* oldTail = tail;
    tail = oldTail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete oldTail;
    return true;
}
bool DoublyList::delBefore(const std::string& t) {
    Node* p=findNode(t);
    if(!p||!p->prev)return false;
    eraseNode(p->prev);
    return true;
}
bool DoublyList::delAfter(const std::string& t) {
    Node* p=findNode(t);
    if(!p||!p->next)return false;
    eraseNode(p->next);
    return true;
}
bool DoublyList::remove(const std::string& v) {
    Node* p=findNode(v);
    if(!p)return false;
    eraseNode(p);
    return true;
}
bool DoublyList::find(const std::string& v) const  {
    return findNode(v)!=nullptr;
}
bool DoublyList::getHead(std::string& v) const  {
    if(!head)return false;
    v=head->value;
    return true;
}
bool DoublyList::getTail(std::string& v) const  {
    if(!tail)return false;
    v=tail->value;
    return true;
}
void DoublyList::print(std::ostream& out) const  {
    for (Node* p = head; p; p = p->next) out << " " << p->value;
}
void DoublyList::printReverse(std::ostream& out) const  {
    for (Node* p = tail; p; p = p->prev) out << " " << p->value;
}

Buffer<std::string> DoublyList::toArray() const {
    Buffer<std::string> result;
    for (Node* p = head; p; p = p->next) result.push_back(p->value);
    return result;
}

void DoublyList::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}
