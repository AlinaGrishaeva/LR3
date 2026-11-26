#pragma once
#include <string>
#include <utility>
#include "Buffer.h"
#include <utility>
#include <ostream>
class AVLTree  {
    struct Node  {
        std::string value;
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(std::string v) : value(std::move(v)) {}
    }
    ;
    Node* root = nullptr;
    static int height(Node* p);
    static void fix(Node* p);
    static int factor(Node* p);
    static Node* rotateLeft(Node* p);
    static Node* rotateRight(Node* p);
    static Node* balance(Node* p);
    static Node* insertNode(Node* p,const std::string& v,bool& added);
    static Node* removeNode(Node* p,const std::string& v,bool& removed);
    static Node* findMin(Node* p);
    static Node* removeMin(Node* p);
    static void clear(Node* p);
    static void collect(Node* p, Buffer<std::string>& result);
    static void inorder(Node* p,std::ostream& out);
    static void preorder(Node* p,std::ostream& out);
    static void postorder(Node* p,std::ostream& out);
    static void showNode(Node* p,int depth,std::ostream& out);
    public:
    AVLTree()=default;
    ~AVLTree();
    AVLTree(const AVLTree&)=delete;
    AVLTree& operator=(const AVLTree&)=delete;
    bool insert(const std::string& value);
    bool remove(const std::string& value);
    [[nodiscard]] bool find(const std::string& value) const;
    void print(std::ostream& out) const;
    void printPreorder(std::ostream& out) const;
    void printPostorder(std::ostream& out) const;
    void show(std::ostream& out) const;
    [[nodiscard]] Buffer<std::string> toArray() const;
    void clear();
}
;
