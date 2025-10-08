#include <iostream>

template <typename T>
class BinarySearchTree{
private:
    struct Node {
        T val;
        Node* left;
        Node* right;
        Node(T val) : val{val}, left{nullptr}, right{nullptr} {}
    };
    Node* root;
    size_t size_{0};
public:
    BinarySearchTree() : root{nullptr} {}

    void _print(Node* node) {
        if(!node) {
            return;
        }
        _print(node->left);
        std::cout << node->val << " ";
        _print(node->right);
    }

    void print() {
        _print(root);
        std::cout <<std::endl;
    }

    Node* _insert(Node* node, T val) {
        if(!node) {
            return new Node(val);
        }
        if(val < node->val) {
            node->left = _insert(node->left, val);
        }else{
            node->right = _insert(node->right, val);
        }
        return node;
    }

    void insert(T val) {
        root = _insert(root, val);
        ++size_;
    }

    void remove(T val) {
        root = _remove(root, val);
        --size_;
    }

    Node* _remove(Node* node, T val) {
        if(!node) { return nullptr; }
        if(val < node->val) { 
            node->left = _remove(node->left, val); 
            return node;
        }
        if(val > node->val) { 
            node->right = _remove(node->right, val); 
            return node;
        }
        else {
            if(!node->left) {
                Node* ret = node->right;
                delete(node);
                return ret;
            }
            if(!node->right) {
                Node* ret = node->left;
                delete(node);
                return ret;
            }
        }
        Node* suc = successor(node);
        std::swap(suc->val, node->val);
        node->right = _remove(node->right, suc->val);
        return node;
    }

    bool search(T val) const{
        Node* n = root;
        while(n) {
            if(n->val == val) {
                return true;
            }
            else if(n->val < val) {
                n = n->right;
            }
            else {
                n = n->left;
            }
        }
        return false;
    }

    size_t recursiveHight(Node* node) const{
        if(!node) {
            return 0;
        }
        int l = recursiveHight(node->left);
        int r = recursiveHight(node->right);
        return l > r ? 1 + l : 1 + r;
    }

    size_t getHight() const{
        return recursiveHight(root);
    }

    T getMin() const{
        Node* n = root;
        while(n && n->left) {
            n = n->left;
        }
        return n->val;
    }

    T getMax() const{
        Node* n = root;
        while(n && n->right) {
            n = n->right;
        }
        return n->val;
    }

    Node* successor(Node* node) const{
        Node* n = root;
        Node* suc = nullptr;
        while(n) {
            if(n->val > node->val) {
                suc = n;
                n = n->left;
            }
            else {
                n = n->right;
            }
        }
        return suc;
    }

    Node* predcessor(Node* node) const {
        Node* n = root;
        Node* pred = nullptr;
        while(n) {
            if(n->val >= node->val) {
                n = n->left;
            }
            else {
                pred = n;
                n = n->right;
            }
        }
        return pred;
    }
};

int main() {
    BinarySearchTree<int> bst;
    bst.insert(1);
    bst.insert(2);
    bst.insert(3);
    bst.insert(0);
    bst.print();
    std::cout << bst.getMax() << std::endl;
    std::cout << bst.getHight() << std::endl;
    std::cout << bst.getMin() << std::endl;
    std::cout << bst.search(2) << std::endl;
    bst.remove(2);
    bst.print();
    std::cout << bst.getMax() << std::endl;
    std::cout << bst.getMin() << std::endl;
    return 0;
}