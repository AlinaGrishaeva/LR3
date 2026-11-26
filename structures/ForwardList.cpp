#include "ForwardList.h"
ForwardList::~ForwardList() {
    while(delHead())  {
    }
}
void ForwardList::pushHead(const std::string& v) {
    head=new Node(v,head);
}
void ForwardList::pushTail(const std::string& v) {
    if(!head) {
        pushHead(v);
        return;
    }
    Node* p=head;
    while(p->next)p=p->next;
    p->next=new Node(v);
}
bool ForwardList::find(const std::string& v) const  {
    for(Node* p=head;p;p=p->next)if(p->value==v)return true;
    return false;
}
bool ForwardList::insertAfter(const std::string& t,const std::string& v) { // NOLINT(bugprone-easily-swappable-parameters)
    for(Node* p=head;p;p=p->next)if(p->value==t) {
        p->next=new Node(v,p->next);
        return true;
    }
    return false;
}
bool ForwardList::insertBefore(const std::string& t,const std::string& v) { // NOLINT(bugprone-easily-swappable-parameters)
    if(!head)return false;
    if(head->value==t) {
        pushHead(v);
        return true;
    }
    for(Node* p=head;p->next;p=p->next)if(p->next->value==t) {
        p->next=new Node(v,p->next);
        return true;
    }
    return false;
}
bool ForwardList::delHead() {
    if(!head)return false;
    Node* p=head;
    head=head->next;
    delete p;
    return true;
}
bool ForwardList::delTail() {
    if(!head)return false;
    if(!head->next)return delHead();
    Node* p=head;
    while(p->next->next)p=p->next;
    delete p->next;
    p->next=nullptr;
    return true;
}
bool ForwardList::remove(const std::string& v) {
    if(!head)return false;
    if(head->value==v)return delHead();
    for(Node* p=head;p->next;p=p->next)if(p->next->value==v) {
        Node* q=p->next;
        p->next=q->next;
        delete q;
        return true;
    }
    return false;
}
bool ForwardList::delAfter(const std::string& t) {
    for(Node* p=head;p;p=p->next)if(p->value==t&&p->next) {
        Node* q=p->next;
        p->next=q->next;
        delete q;
        return true;
    }
    return false;
}
bool ForwardList::delBefore(const std::string& t) {
    if(!head||!head->next)return false;
    if(head->next->value==t)return delHead();
    for(Node* p=head;p->next&&p->next->next;p=p->next)if(p->next->next->value==t) {
        Node* q=p->next;
        p->next=q->next;
        delete q;
        return true;
    }
    return false;
}
bool ForwardList::getHead(std::string& v) const  {
    if(!head)return false;
    v=head->value;
    return true;
}
bool ForwardList::getTail(std::string& v) const  {
    if(!head)return false;
    Node* p=head;
    while(p->next)p=p->next;
    v=p->value;
    return true;
}
void ForwardList::print(std::ostream& out) const  {
    for (Node* p = head; p; p = p->next) out << " " << p->value;
}

Buffer<std::string> ForwardList::toArray() const {
    Buffer<std::string> result;
    for (Node* p = head; p; p = p->next) result.push_back(p->value);
    return result;
}

void ForwardList::clear() { while (delHead()) {} }
