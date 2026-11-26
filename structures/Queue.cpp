#include "Queue.h"
Queue::~Queue() {
    std::string v;
    while(pop(v))  {
    }
}
void Queue::push(const std::string& v) {
    Node* p=new Node(v);
    if(tail)tail->next=p;
    else head=p;
    tail=p;
}
bool Queue::pop(std::string& v) {
    if(!head)return false;
    Node* p=head;
    v=p->value;
    head=head->next;
    if(!head)tail=nullptr;
    delete p;
    return true;
}
bool Queue::get(std::string& v) const  {
    if(!head)return false;
    v=head->value;
    return true;
}
void Queue::print(std::ostream& out) const  {
    for (Node* p = head; p; p = p->next) out << " " << p->value;
}

Buffer<std::string> Queue::toArray() const {
    Buffer<std::string> result;
    for (Node* p = head; p; p = p->next) result.push_back(p->value);
    return result;
}

void Queue::clear() { std::string value; while (pop(value)) {} }
