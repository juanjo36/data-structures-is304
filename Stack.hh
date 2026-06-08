#ifndef STACK_HH
#define STACK_HH

#include "List.hh"
#include <iostream>

using namespace std;

template <typename T>
class Stack {
private:
    List<T> storage;

public:
    Stack() {}

    Stack(const Stack<T> &other) {
        storage = other.storage;
    }

    bool empty() const {
        return storage.empty();
    }

    unsigned int size() const {
        return storage.size();
    }

    void push(const T& elem) {
        storage.push_front(elem);
    }

    void pop() {
        storage.pop_front();
    }

    const T& top() const {
        return storage.front();
    }

    T& top() {
        return storage.front();
    }

    void print() const {
        if (empty()) {
            cout << "Stack is empty" << endl;
        } else {
            cout << "Top -> " << top() << endl;
            storage.print();
        }
    }
};

#endif