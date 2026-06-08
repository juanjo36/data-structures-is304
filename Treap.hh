#ifndef TREAP_HH
#define TREAP_HH

#include <iostream>
#include <cstdlib>
#include <ctime>

template <typename K, typename V>
class Treap {
private:
    class Node {
    private:
        K key;
        V val;
        int priority;
        Node* left;
        Node* right;
    
    public:
        Node() : key(), val(), priority(0), left(nullptr), right(nullptr) {}
        Node(const K& k, const V& v) 
            : key(k), val(v), priority(rand()), left(nullptr), right(nullptr) {}

        const K& getKey() const { return key; }
        const V& getValue() const { return val; }
        V& getValue() { return val; }
        int getPriority() const { return priority; }
        Node* getLeft() const { return left; }
        Node* getRight() const { return right; }

        void setValue(const V& v) { val = v; }
        void setLeft(Node* n) { left = n; }
        void setRight(Node* n) { right = n; }

        bool hasLeft() const { return left != nullptr; }
        bool hasRight() const { return right != nullptr; }
    };
    
    Node* root;
    unsigned int sz;

public:
    Treap() : root(nullptr), sz(0) {
        srand(time(nullptr));
    }

    ~Treap() {
        destroy(root);
        root = nullptr;
        sz = 0;
    }

    unsigned int size() const { return sz; }
    bool empty() const { return root == nullptr; }

    void insert(const K& key, const V& val) {
        insertHelper(key, val, root);
    }

    V* find(const K& key) {
        Node* node = findNode(key, root);
        return node == nullptr ? nullptr : &node->getValue();
    }

    const V* find(const K& key) const {
        const Node* node = findNodeConst(key, root);
        return node == nullptr ? nullptr : &node->getValue();
    }

    bool contains(const K& key) const {
        return findNodeConst(key, root) != nullptr;
    }

    void remove(const K& key) {
        root = removeHelper(key, root);
    }

    void print() const {
        printInOrder(root);
        std::cout << std::endl;
    }

private:
    void insertHelper(const K& key, const V& val, Node*& n) {
        if (n == nullptr) {
            n = new Node(key, val);
            sz++;
            return;
        }

        if (key < n->getKey()) {
            insertHelper(key, val, n->getLeft());
            if (n->getLeft()->getPriority() > n->getPriority()) {
                rotateRight(n);
            }
        } else if (n->getKey() < key) {
            insertHelper(key, val, n->getRight());
            if (n->getRight()->getPriority() > n->getPriority()) {
                rotateLeft(n);
            }
        } else {
            n->setValue(val);
        }
    }

    Node* findNode(const K& key, Node* n) const {
        while (n != nullptr) {
            if (key < n->getKey()) {
                n = n->getLeft();
            } else if (n->getKey() < key) {
                n = n->getRight();
            } else {
                return n;
            }
        }
        return nullptr;
    }

    const Node* findNodeConst(const K& key, const Node* n) const {
        while (n != nullptr) {
            if (key < n->getKey()) {
                n = n->getLeft();
            } else if (n->getKey() < key) {
                n = n->getRight();
            } else {
                return n;
            }
        }
        return nullptr;
    }

    void rotateLeft(Node*& n) {
        if (n == nullptr || !n->hasRight()) return;

        Node* y = n->getRight();
        n->setRight(y->getLeft());
        y->setLeft(n);
        n = y;
    }

    void rotateRight(Node*& n) {
        if (n == nullptr || !n->hasLeft()) return;

        Node* y = n->getLeft();
        n->setLeft(y->getRight());
        y->setRight(n);
        n = y;
    }

    Node* removeHelper(const K& key, Node* n) {
        if (n == nullptr) {
            return nullptr;
        }

        if (key < n->getKey()) {
            n->setLeft(removeHelper(key, n->getLeft()));
        } else if (n->getKey() < key) {
            n->setRight(removeHelper(key, n->getRight()));
        } else {
            if (!n->hasLeft() && !n->hasRight()) {
                delete n;
                sz--;
                return nullptr;
            }

            if (!n->hasLeft()) {
                Node* temp = n->getRight();
                delete n;
                sz--;
                return temp;
            }

            if (!n->hasRight()) {
                Node* temp = n->getLeft();
                delete n;
                sz--;
                return temp;
            }

            if (n->getLeft()->getPriority() > n->getRight()->getPriority()) {
                rotateRight(n);
                n->setRight(removeHelper(key, n->getRight()));
            } else {
                rotateLeft(n);
                n->setLeft(removeHelper(key, n->getLeft()));
            }
        }

        return n;
    }

    void destroy(Node* n) {
        if (n == nullptr) return;
        destroy(n->getLeft());
        destroy(n->getRight());
        delete n;
    }

    void printInOrder(Node* n) const {
        if (n == nullptr) return;
        
        printInOrder(n->getLeft());
        std::cout << "(" << n->getKey() << "," << n->getPriority() << ") ";
        printInOrder(n->getRight());
    }
};

#endif