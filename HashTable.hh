#ifndef HASHTABLE_HH
#define HASHTABLE_HH

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename K, typename V>
class HashTable {
private:
    class Node {
    private:
        K key;
        V val;
        Node* next;

    public:
        Node(const K& k, const V& v) : key(k), val(v), next(nullptr) {}

        const K& getKey() const { return key; }
        const V& getVal() const { return val; }
        V& getVal() { return val; }

        Node* getNext() const { return next; }
        void setNext(Node* n) { next = n; }
        void setVal(const V& v) { val = v; }
    };

    std::vector<Node*> buckets;
    unsigned int sz;
    float maxLoad;

    unsigned int hash(const K& key) const {
        return hashKey(key) % buckets.size();
    }

public:
    HashTable(unsigned int cap = 16, float maxLoadFactor = 0.75f)
        : buckets(cap == 0 ? 1 : cap, nullptr), sz(0), maxLoad(maxLoadFactor) {}

    HashTable(const HashTable& other) : buckets(1, nullptr), sz(0), maxLoad(0.75f) {
        copyFrom(other);
    }

    HashTable& operator=(const HashTable& other) {
        if (this == &other) return *this;
        clear();
        buckets.assign(1, nullptr);
        sz = 0;
        maxLoad = 0.75f;
        copyFrom(other);
        return *this;
    }

    ~HashTable() {
        clear();
    }

    unsigned int size() const { return sz; }
    bool empty() const { return sz == 0; }
    unsigned int capacity() const { return buckets.size(); }

    float loadFactor() const {
        if (buckets.empty()) return 0.0f;
        return static_cast<float>(sz) / buckets.size();
    }

    void insert(const K& key, const V& val) {
        if ((sz + 1) > static_cast<unsigned int>(maxLoad * buckets.size())) {
            rehash(buckets.size() * 2);
        }

        unsigned int index = hash(key);
        Node* current = buckets[index];

        while (current != nullptr) {
            if (current->getKey() == key) {
                current->setVal(val);
                return;
            }
            current = current->getNext();
        }

        Node* newNode = new Node(key, val);
        newNode->setNext(buckets[index]);
        buckets[index] = newNode;
        sz++;
    }

    bool contains(const K& key) const {
        unsigned int index = hash(key);
        Node* current = buckets[index];

        while (current != nullptr) {
            if (current->getKey() == key) {
                return true;
            }
            current = current->getNext();
        }

        return false;
    }

    V& find(const K& key) {
        unsigned int index = hash(key);
        Node* current = buckets[index];

        while (current != nullptr) {
            if (current->getKey() == key) {
                return current->getVal();
            }
            current = current->getNext();
        }

        throw std::runtime_error("Key not found");
    }

    const V& find(const K& key) const {
        unsigned int index = hash(key);
        Node* current = buckets[index];

        while (current != nullptr) {
            if (current->getKey() == key) {
                return current->getVal();
            }
            current = current->getNext();
        }

        throw std::runtime_error("Key not found");
    }

    void remove(const K& key) {
        unsigned int index = hash(key);
        Node* current = buckets[index];
        Node* prev = nullptr;

        while (current != nullptr) {
            if (current->getKey() == key) {
                if (prev == nullptr) {
                    buckets[index] = current->getNext();
                } else {
                    prev->setNext(current->getNext());
                }
                delete current;
                sz--;
                return;
            }
            prev = current;
            current = current->getNext();
        }
    }

    void clear() {
        for (unsigned int i = 0; i < buckets.size(); i++) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* temp = current;
                current = current->getNext();
                delete temp;
            }
            buckets[i] = nullptr;
        }
        sz = 0;
    }

    V& operator[](const K& key) {
        if ((sz + 1) > static_cast<unsigned int>(maxLoad * buckets.size())) {
            rehash(buckets.size() * 2);
        }

        unsigned int index = hash(key);
        Node* current = buckets[index];

        while (current != nullptr) {
            if (current->getKey() == key) {
                return current->getVal();
            }
            current = current->getNext();
        }

        Node* newNode = new Node(key, V());
        newNode->setNext(buckets[index]);
        buckets[index] = newNode;
        sz++;
        return newNode->getVal();
    }

    void print() const {
        for (unsigned int i = 0; i < buckets.size(); i++) {
            if (buckets[i] != nullptr) {
                std::cout << "[" << i << "] -> ";
                Node* current = buckets[i];
                while (current != nullptr) {
                    std::cout << current->getKey() << ":" << current->getVal();
                    if (current->getNext() != nullptr) std::cout << " -> ";
                    current = current->getNext();
                }
                std::cout << std::endl;
            }
        }
    }

    void rehash(unsigned int newCapacity) {
        if (newCapacity == 0) newCapacity = 1;
        std::vector<Node*> newBuckets(newCapacity, nullptr);

        for (unsigned int i = 0; i < buckets.size(); i++) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* next = current->getNext();
                unsigned int newIndex = hashKey(current->getKey()) % newCapacity;
                current->setNext(newBuckets[newIndex]);
                newBuckets[newIndex] = current;
                current = next;
            }
            buckets[i] = nullptr;
        }

        buckets.swap(newBuckets);
    }

private:
    unsigned int hashKey(const std::string& key) const {
        unsigned int h = 0;
        for (unsigned int i = 0; i < key.size(); i++) {
            h = h * 31 + static_cast<unsigned char>(key[i]);
        }
        return h;
    }

    unsigned int hashKey(int key) const { return static_cast<unsigned int>(key); }
    unsigned int hashKey(unsigned int key) const { return key; }
    unsigned int hashKey(long key) const { return static_cast<unsigned int>(key); }
    unsigned int hashKey(unsigned long key) const { return static_cast<unsigned int>(key); }
    unsigned int hashKey(long long key) const { return static_cast<unsigned int>(key); }
    unsigned int hashKey(unsigned long long key) const { return static_cast<unsigned int>(key); }

    void copyFrom(const HashTable& other) {
        buckets.assign(other.buckets.size(), nullptr);
        sz = 0;
        maxLoad = other.maxLoad;

        for (unsigned int i = 0; i < other.buckets.size(); i++) {
            Node* current = other.buckets[i];
            Node* tail = nullptr;
            while (current != nullptr) {
                Node* newNode = new Node(current->getKey(), current->getVal());
                if (buckets[i] == nullptr) {
                    buckets[i] = newNode;
                } else {
                    tail->setNext(newNode);
                }
                tail = newNode;
                current = current->getNext();
                sz++;
            }
        }
    }
};

#endif
