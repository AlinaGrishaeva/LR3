#include "Stack.h"
Stack::~Stack() {
    std::string v;
    while(pop(v))  {
    }
}
void Stack::push(const std::string& v) {
    top=new Node(v,top);
}
bool Stack::pop(std::string& v) {
    if(!top)return false;
    Node* p=top;
    v=p->value;
    top=p->next;
    delete p;
    return true;
}
bool Stack::get(std::string& v) const  {
    if(!top)return false;
    v=top->value;
    return true;
}
void Stack::print(std::ostream& out) const  {
    for (Node* p = top; p; p = p->next) out << " " << p->value;
}

Buffer<std::string> Stack::toArray() const {
    Buffer<std::string> result;
    for (Node* p = top; p; p = p->next) result.push_back(p->value);
    return result;
}

void Stack::clear() { std::string value; while (pop(value)) {} }
