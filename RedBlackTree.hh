#ifndef REDBLACKTREE_HH
#define REDBLACKTREE_HH

#include <iostream>

template <typename K, typename V>
class RedBlackTree {
private:
    class Node {
    public:
        enum Color { RED, BLACK };

    private:
        K key;
        V val;
        Node* left;
        Node* right;
        Node* parent;
        Color color;
    
    public:
        Node() : key(), val(), left(nullptr), right(nullptr), parent(nullptr), color(RED) {}
        Node(const K& k, const V& v) : key(k), val(v), left(nullptr), right(nullptr), parent(nullptr), color(RED) {}

        const K& getKey() const { return key; }
        const V& getValue() const { return val; }
        V& getValue() { return val; }
        Node* getLeft() const { return left; }
        Node* getRight() const { return right; }
        Node* getParent() const { return parent; }
        Color getColor() const { return color; }

        void setValue(const V& v) { val = v; }
        void setLeft(Node* n) { left = n; }
        void setRight(Node* n) { right = n; }
        void setParent(Node* n) { parent = n; }
        void setColor(Color c) { color = c; }
        void setKey(const K& k) { key = k; }

        bool hasLeft() const { return left != nullptr; }
        bool hasRight() const { return right != nullptr; }
        bool hasParent() const { return parent != nullptr; }
        bool isRed() const { return color == RED; }
        bool isBlack() const { return color == BLACK; }
    };
    
    Node* root;
    unsigned int sz;

public:
    RedBlackTree() : root(nullptr), sz(0) {}
    

    ~RedBlackTree() {
        destroy(root);
        root = nullptr;
        sz = 0;
    }

    unsigned int size() const { return sz; }
    bool empty() const { return root == nullptr; }

    void insert(const K& key, const V& val) {
        if (empty()) {
            root = new Node(key, val);
            root->setColor(Node::BLACK);
            sz = 1;
            return;
        }

        Node* current = root;
        Node* parent = nullptr;

        while (current != nullptr) {
            parent = current;
            if (key < current->getKey()) {
                current = current->getLeft();
            } else if (current->getKey() < key) {
                current = current->getRight();
            } else {
                current->setValue(val);
                return;
            }
        }

        Node* newNode = new Node(key, val);
        newNode->setParent(parent);

        if (key < parent->getKey()) {
            parent->setLeft(newNode);
        } else {
            parent->setRight(newNode);
        }

        sz++;
        fixInsert(newNode);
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
        Node* node = findNode(key, root);
        if (node == nullptr) return;
        deleteNode(node);
    }

    void print() const {
        printInOrder(root);
        std::cout << std::endl;
    }

private:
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
    
    void rotateLeft(Node* n) {
        if (n == nullptr || !n->hasRight()) return;

        Node* y = n->getRight();

        n->setRight(y->getLeft());
        if (y->hasLeft()) {
            y->getLeft()->setParent(n);
        }

        y->setParent(n->getParent());

        if (!n->hasParent()) {
            root = y;
        } else if (n == n->getParent()->getLeft()) {
            n->getParent()->setLeft(y);
        } else {
            n->getParent()->setRight(y);
        }

        y->setLeft(n);
        n->setParent(y);
    }
    
    void rotateRight(Node* n) {
        if (n == nullptr || !n->hasLeft()) return;

        Node* y = n->getLeft();

        n->setLeft(y->getRight());
        if (y->hasRight()) {
            y->getRight()->setParent(n);
        }

        y->setParent(n->getParent());

        if (!n->hasParent()) {
            root = y;
        } else if (n == n->getParent()->getRight()) {
            n->getParent()->setRight(y);
        } else {
            n->getParent()->setLeft(y);
        }

        y->setRight(n);
        n->setParent(y);
    }

    void fixInsert(Node* n) {
        while (n->hasParent() && n->getParent()->isRed()) {
            Node* parent = n->getParent();
            Node* grandparent = parent->getParent();

            if (grandparent == nullptr) break;

            if (parent == grandparent->getLeft()) {
                Node* uncle = grandparent->getRight();

                if (uncle != nullptr && uncle->isRed()) {
                    parent->setColor(Node::BLACK);
                    uncle->setColor(Node::BLACK);
                    grandparent->setColor(Node::RED);
                    n = grandparent;
                }
                else {
                    if (n == parent->getRight()) {
                        n = parent;
                        rotateLeft(n);
                        parent = n->getParent();
                    }

                    parent->setColor(Node::BLACK);
                    grandparent->setColor(Node::RED);
                    rotateRight(grandparent);
                }
            }
            else {
                Node* uncle = grandparent->getLeft();

                if (uncle != nullptr && uncle->isRed()) {
                    parent->setColor(Node::BLACK);
                    uncle->setColor(Node::BLACK);
                    grandparent->setColor(Node::RED);
                    n = grandparent;
                }
                else {
                    if (n == parent->getLeft()) {
                        n = parent;
                        rotateRight(n);
                        parent = n->getParent();
                    }

                    parent->setColor(Node::BLACK);
                    grandparent->setColor(Node::RED);
                    rotateLeft(grandparent);
                }
            }
        }

        if (root != nullptr) {
            root->setColor(Node::BLACK);
        }
    }

    void deleteNode(Node* n) {
        Node* replacement = nullptr;
        Node* parent = nullptr;

        if (!n->hasLeft() || !n->hasRight()) {
            replacement = n->hasLeft() ? n->getLeft() : n->getRight();
            parent = n->getParent();

            if (parent == nullptr) {
                root = replacement;
            } else if (n == parent->getLeft()) {
                parent->setLeft(replacement);
            } else {
                parent->setRight(replacement);
            }

            if (replacement != nullptr) {
                replacement->setParent(parent);
            }

            if (n->isBlack()) {
                fixDelete(replacement, parent);
            }

            delete n;
            sz--;
        }
        else {
            Node* successor = minimum(n->getRight());

            n->setKey(successor->getKey());
            n->setValue(successor->getValue());

            deleteNode(successor);
        }
    }

    void fixDelete(Node* n, Node* parent) {
        while (n != root && n != nullptr && n->isBlack()) {
            if (parent == nullptr) break;

            if (n == parent->getLeft()) {
                Node* sibling = parent->getRight();

                if (sibling != nullptr && sibling->isRed()) {
                    sibling->setColor(Node::BLACK);
                    parent->setColor(Node::RED);
                    rotateLeft(parent);
                    sibling = parent->getRight();
                }

                if (sibling != nullptr &&
                    sibling->isBlack() &&
                    (!sibling->hasLeft() || sibling->getLeft()->isBlack()) &&
                    (!sibling->hasRight() || sibling->getRight()->isBlack())) {
                    sibling->setColor(Node::RED);
                    n = parent;
                    parent = n->getParent();
                }
                else if (sibling != nullptr && sibling->isBlack()) {
                    if (!sibling->hasRight() || sibling->getRight()->isBlack()) {
                        if (sibling->hasLeft()) {
                            sibling->getLeft()->setColor(Node::BLACK);
                        }
                        sibling->setColor(Node::RED);
                        rotateRight(sibling);
                        sibling = parent->getRight();
                    }

                    sibling->setColor(parent->getColor());
                    parent->setColor(Node::BLACK);
                    if (sibling->hasRight()) {
                        sibling->getRight()->setColor(Node::BLACK);
                    }
                    rotateLeft(parent);
                    n = root;
                }
            }
            else {
                Node* sibling = parent->getLeft();

                if (sibling != nullptr && sibling->isRed()) {
                    sibling->setColor(Node::BLACK);
                    parent->setColor(Node::RED);
                    rotateRight(parent);
                    sibling = parent->getLeft();
                }

                if (sibling != nullptr &&
                    sibling->isBlack() &&
                    (!sibling->hasLeft() || sibling->getLeft()->isBlack()) &&
                    (!sibling->hasRight() || sibling->getRight()->isBlack())) {
                    sibling->setColor(Node::RED);
                    n = parent;
                    parent = n->getParent();
                }
                else if (sibling != nullptr && sibling->isBlack()) {
                    if (!sibling->hasLeft() || sibling->getLeft()->isBlack()) {
                        if (sibling->hasRight()) {
                            sibling->getRight()->setColor(Node::BLACK);
                        }
                        sibling->setColor(Node::RED);
                        rotateLeft(sibling);
                        sibling = parent->getLeft();
                    }

                    sibling->setColor(parent->getColor());
                    parent->setColor(Node::BLACK);
                    if (sibling->hasLeft()) {
                        sibling->getLeft()->setColor(Node::BLACK);
                    }
                    rotateRight(parent);
                    n = root;
                }
            }
        }

        if (n != nullptr) {
            n->setColor(Node::BLACK);
        }
    }

    Node* minimum(Node* n) const {
        if (n == nullptr) return nullptr;
        while (n->hasLeft()) {
            n = n->getLeft();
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
        std::cout << n->getKey() << "(" << (n->isRed() ? "R" : "B") << ") ";
        printInOrder(n->getRight());
    }
};

#endif