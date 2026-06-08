#ifndef QUEUE_HH
#define QUEUE_HH

#include "List.hh"

template <typename T>
class Queue {
private:
    List<T> storage;

public:
    Queue() {

    }

    Queue(const Queue<T> &other) {
        storage = other.storage;
    }

    bool empty() const {
        return storage.empty();
    }

    unsigned int size() const {
        return storage.size();
    }

    void push(const T& elem) {
        storage.push_back(elem);
    }

    void pop() {
        storage.pop_front();
    }

    const T& front() const {
        return storage.front();
    }

    T& front () {
        return storage.front();
    }

};
#endif