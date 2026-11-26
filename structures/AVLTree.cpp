#include "AVLTree.h"
#include <algorithm>
#include <cstddef>
int AVLTree::height(Node* p) {
    return p?p->height:0;
}
void AVLTree::fix(Node* p) {
    p->height=std::max(height(p->left),height(p->right))+1;
}
int AVLTree::factor(Node* p) {
    return height(p->right)-height(p->left);
}
AVLTree::Node* AVLTree::rotateRight(Node* p) {
    Node* q=p->left;
    p->left=q->right;
    q->right=p;
    fix(p);
    fix(q);
    return q;
}
AVLTree::Node* AVLTree::rotateLeft(Node* p) {
    Node* q=p->right;
    p->right=q->left;
    q->left=p;
    fix(p);
    fix(q);
    return q;
}
AVLTree::Node* AVLTree::balance(Node* p) {
    fix(p);
    if(factor(p)==2) {
        if(factor(p->right)<0)p->right=rotateRight(p->right);
        return rotateLeft(p);
    }
    if(factor(p)==-2) {
        if(factor(p->left)>0)p->left=rotateLeft(p->left);
        return rotateRight(p);
    }
    return p;
}
AVLTree::Node* AVLTree::insertNode(Node* p,const std::string& v,bool& added) {
    if(!p) {
        added=true;
        return new Node(v);
    }
    if(v<p->value)p->left=insertNode(p->left,v,added);
    else if(v>p->value)p->right=insertNode(p->right,v,added);
    else return p;
    return balance(p);
}
AVLTree::Node* AVLTree::findMin(Node* p) {
    while(p->left)p=p->left;
    return p;
}
AVLTree::Node* AVLTree::removeMin(Node* p) {
    if(!p->left)return p->right;
    p->left=removeMin(p->left);
    return balance(p);
}
AVLTree::Node* AVLTree::removeNode(Node* p,const std::string& v,bool& removed) {
    if(!p)return nullptr;
    if(v<p->value)p->left=removeNode(p->left,v,removed);
    else if(v>p->value)p->right=removeNode(p->right,v,removed);
    else {
        removed=true;
        Node* l=p->left;
        Node* r=p->right;
        delete p;
        if(!r)return l;
        Node* m=findMin(r);
        m->right=removeMin(r);
        m->left=l;
        return balance(m);
    }
    return balance(p);
}
void AVLTree::clear(Node* p) {
    if(!p)return;
    clear(p->left);
    clear(p->right);
    delete p;
}
AVLTree::~AVLTree() {
    clear(root);
}
bool AVLTree::insert(const std::string& v) {
    bool added=false;
    root=insertNode(root,v,added);
    return added;
}
bool AVLTree::remove(const std::string& v) {
    bool removed=false;
    root=removeNode(root,v,removed);
    return removed;
}
bool AVLTree::find(const std::string& v) const  {
    Node* p=root;
    while(p) {
        if(v==p->value)return true;
        p=v<p->value?p->left:p->right;
    }
    return false;
}
void AVLTree::inorder(Node* p, std::ostream& out)  {
    if (!p) return;
    inorder(p->left, out);
    out << ' ' << p->value;
    inorder(p->right, out);
}
void AVLTree::preorder(Node* p, std::ostream& out)  {
    if (!p) return;
    out << ' ' << p->value;
    preorder(p->left, out);
    preorder(p->right, out);
}
void AVLTree::postorder(Node* p, std::ostream& out)  {
    if (!p) return;
    postorder(p->left, out);
    postorder(p->right, out);
    out << ' ' << p->value;
}
void AVLTree::print(std::ostream& out) const  {
    inorder(root, out);
}
void AVLTree::printPreorder(std::ostream& out) const  {
    preorder(root, out);
}
void AVLTree::printPostorder(std::ostream& out) const  {
    postorder(root, out);
}
void AVLTree::showNode(Node* p, int depth, std::ostream& out)  {
    if (!p) return;
    showNode(p->right, depth + 1, out);
    out << std::string(static_cast<std::size_t>(depth) * 4u, ' ') << p->value << '\n';
    showNode(p->left, depth + 1, out);
}
void AVLTree::show(std::ostream& out) const  {
    showNode(root, 0, out);
}

void AVLTree::collect(Node* p, Buffer<std::string>& result) {
    if (!p) return;
    collect(p->left, result);
    result.push_back(p->value);
    collect(p->right, result);
}
Buffer<std::string> AVLTree::toArray() const {
    Buffer<std::string> result;
    collect(root, result);
    return result;
}

void AVLTree::clear() { clear(root); root = nullptr; }
