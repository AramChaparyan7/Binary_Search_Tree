#include <iostream>

template <typename T>
class BinarySearchTree{
private:
    struct Node {
        int val;
        Node* parent;
        Node* left;
        Node* right;
    };
    Node* root;
public:
    BinarySearchTree() : root{nullptr} {}
    void insert(int val) {
        Node* n = root;
        Node* p = nullptr;
        while(n) {
            p = n;
            if(val < n->val) {
                n = n->left;
            }else{
                n = n->right;
            }
        } 
        Node* new_node = new Node(val);
        if(p == nullptr) {
            root = new_node;
        }
        else if(p->val < val){
            new_node->parent = p;
            p.left = new_node;
        }
        else {
            new_node->parent = p;
            p.right = new_node;      
        }
    }

    void transplant(Node* u, Node* v) {
        if(!u) {
            root = v;
        }
        else if(u == u->parent->left) {
            u->parent->left = v;
        }
        else {
            u->parent->right = v;
        }
        u->parent = v.parent;
    } 

    void remove(int val) {
        Node* n = search(val);
        if(!n) {
            return;
        }
        if(!n->left) {
            transplant(n, n->right);
        }
        else if(!n->right) {
            transplant(n, n->left);
        }
        else {
            Node* s = successor(n);
            if(s->parent != n) {
                transplant(s, s.right);
                s.right = n->right;
                s->right->parent = y;
            }
            transplant(n, y);
            s.left = n->left;
            s->left->parent = y;
        }
    }

    Node* search(int val) const{
        Node* n = root;
        while(n && n->val != val) {
            if(n->val < val) {
                n = n->right;
            }else {
                n = n->left;
            }
        }
        return n;
    }

    int getHight() const{
        
    }

    int getMin() const{
        Node* n = root;
        while(n) {
            n = n->left;
        }
        return n;
    }

    int getMax() const{
        Node* n = root;
        while(n) {
            n = n->rigth;
        }
        return n;
    }

    Node* successor(Node* node) const{
        if(node->right) {
            Node* n = node;
            while(n) {
                n = n->left;
            }
            return n;
        }
        Node* p = node->parent;
        while(p && p->right == node) {
            node = p;
            p = p->parent;
        }
        return p;
    }

    Node* predcessor(Node* node) const {
        if(node->left) {
            Node* n = node;
            while(n) {
                n = n->right;
            }
            return n;
        }
        Node* p = node->parent;
        while(p && p->left == node) {
            node = p;
            p = p->parent;
        }
        return p;
    }
};