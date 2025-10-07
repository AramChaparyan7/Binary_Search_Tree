#include <iostream>

template <typename T>
class BinarySearchTree{
private:
    struct Node {
        int val;
        Node* parent;
        Node* left;
        Node* right;
        Node(int val) : val{val}, parent{nullptr}, left{nullptr}, right{nullptr} {}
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
            p->left = new_node;
        }
        else {
            new_node->parent = p;
            p->right = new_node;      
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
        u->parent = v->parent;
    } 

    void remove(int val) {
        Node* n = search(val);
        if(!n) {
            return;
        }
        if(!n->left) {
            transplant(n, n->right);
            delete(n);
        }
        else if(!n->right) {
            transplant(n, n->left);
            delete(n);
        }
        else {
            Node* s = successor(n);
            if(s->parent != n) {
                transplant(s, s->right);
                s->right = n->right;
                s->right->parent = s;
            }
            transplant(n, s);
            s->left = n->left;
            s->left->parent = s;
            delete(n);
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

    int recursiveHight(Node* node) const{
        if(node == nullptr) {
            return 0;
        }
        int l = recursiveHight(node->left);
        int r = recursiveHight(node->right);
        return l > r ? 1 + l : 1 + r;
    }

    int getHight() const{
        return recursiveHight(root);
    }

    int getMin() const{
        Node* n = root;
        while(n) {
            n = n->left;
        }
        return n->val;
    }

    int getMax() const{
        Node* n = root;
        while(n) {
            n = n->right;
        }
        return n->val;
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

int main() {
    BinarySearchTree<int> bst;
    bst.insert(1);
    bst.insert(2);
    bst.insert(3);
    std::cout << bst.getMax() << std::endl;
    std::cout << bst.getHight() << std::endl;
    std::cout << bst.getMin() << std::endl;
    std::cout << bst.search(2)->val << std::endl;
    bst.remove(3);
    std::cout << bst.getMax() << std::endl;
    return 0;
}