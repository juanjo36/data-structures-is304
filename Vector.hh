#ifndef VECTOR_HH
#define VECTOR_HH

#include <iostream>

using namespace std;

template<typename T>
class Vector {
private:
    
    T* storage;
    unsigned int cap;
    unsigned int sz;

public:
    Vector() {
        cap = 5;
        storage = new T[cap];
        sz = 0;
    }

    Vector(unsigned int c) {
        cap = c;
        storage = new T[cap];
        sz = 0;
    }

    Vector(const Vector<T>& other) {
        sz = other.sz;
        cap = other.cap;
        storage = new T[cap];
        for (unsigned int i = 0; i < sz; i++) {
            storage[i] = other.storage[i];
        }
    }

    ~Vector() {
        delete [] storage;
    }

    
    unsigned int size() const {
        return sz;
    }

    bool empty() const {
        return sz == 0;
    }

    unsigned int capacity() const {
        return cap;
    }
    
    
    void push_back(T elem) {
        resize();
        storage[sz] = elem;
        sz++;
    }

    void push_front(T elem) {
        resize();
        for(unsigned int i = sz; i > 0; i--) {
            storage[i] = storage[i - 1];
        }
        storage[0] = elem;
        sz++;
    }
    
    void pop_back() {
        sz--;
    }
    
    void pop_front() {
        for (unsigned int i = 0; i < sz - 1; i++ ) {
            storage[i] = storage[i + 1];
        }
        sz--;
    }

    const T& front() const {
        return storage[0];
    }

    T& front() {
        return storage[0];
    }

    const T& back() const {
        return storage[sz-1];
    }
  
    T& back() {
        return storage[sz-1];
    }

    const T& at(unsigned int pos) const {
        return storage[pos];
    }

    T& at(unsigned int pos) {
        return storage[pos];
    }

    const T& operator[](unsigned int pos) const {
        return storage[pos];
    }

    T& operator[](unsigned int pos) {
        return storage[pos];
    }

    void shrink_to_fit() {
        if (sz == cap) return;

        if (sz == 0) {
            delete [] storage;
            cap = 5;
            storage = new T[cap];
            return;
        }

        T* newStorage = new T[sz];
        for(unsigned int i = 0; i < sz; i++) {
            newStorage[i] = storage[i];
        }
        delete [] storage;
        storage = newStorage;
        cap = sz;
    }   

    void insert(unsigned int pos, const T& elem) {
        resize();

        for(unsigned int i = sz; i > pos ; i--) {
            storage[i] = storage[i - 1];
        }

        storage[pos] = elem;

        sz++;
    }

    
    void erase(unsigned int pos) {
        unsigned int last = sz - 1;
        for(unsigned i = pos; i < last; i++) {
            storage[i] = storage[i + 1];
        }
        sz--;
    }

    
    void erase(unsigned int from, unsigned int to) {
        unsigned int length = to - from;
        for(unsigned int i = from; i < sz - length; i++) {
            storage[i] = storage[i + length];
        }
        sz = sz - length;
    }

    
    void clear() { sz = 0; } 
    
    
    int find(const T &elem) const {
        for(unsigned int i = 0; i < sz; i++) {  
            if (storage[i] == elem) return i;
        }
        return -1;
    }

    bool contains(const T &elem) const {  
        return find(elem) != -1;
    }

    
    void remove(const T &elem) {  
        int pos = find(elem);
        if (pos == -1) return;
        erase(pos);
    }

    
    void replace(const T &oldVal, const T &newVal) {  
        int pos = find(oldVal);
        if (pos != -1) storage[pos] = newVal;
    }

    
    void remove_all(const T &elem) {
        unsigned int w = 0;
        for(unsigned int i = 0; i < sz; i++) {  
            if(storage[i] != elem) {
                storage[w] = storage[i];
                w++;
            }
        }
        sz = w;
    }

    
    void replace_all(const T &oldVal, const T &newVal) {
        for(unsigned int i = 0; i < sz; i++) {  
            if(storage[i] == oldVal) {
                storage[i] = newVal;
            }
        }
    }

    
    Vector<int> indices_of(const T &elem) const {
        Vector<int> result;
        for(unsigned int i = 0; i < sz; i++) {
            if (storage[i] == elem) {
                result.push_back(i);
            }       
        }
        return result;
    }

    int count(const T &elem) const {
        return indices_of(elem).size();
    }

    
    void swap(unsigned int i, unsigned int j) {
        if(i==j) return;
        T temp = storage[i];
        storage[i] = storage[j];
        storage[j] = temp;
    }

    
    void reverse() {
        for(unsigned int i = 0; i < sz/2; i++) {  
            swap(i, sz-1-i);
        }
    }

    
    void rotate_left(unsigned int k) {  
        if(sz == 0) return;
        k = k % sz;
        if(k == 0) return;

        T* temp = new T[sz];
        unsigned int w = 0;

        for(unsigned int i = k; i < sz; i++) {
            temp[w] = storage[i];
            w++;
        }

        for(unsigned int i = 0; i < k; i++) {
            temp[w] = storage[i];
            w++;
        }

        for(unsigned int i = 0; i < sz; i++) {
            storage[i] = temp[i];
        }

        delete [] temp;

    }

    
    void rotate_right(unsigned int k) {  
        if(sz == 0) return;
        k = k % sz;
        if(k == 0) return;

        rotate_left(sz - k);
    }

    
    void sort() {
        if(sz <= 1) return;
        quicksort(0, sz - 1);
    }

    
    template<typename Predicate>
    bool any(Predicate p) const {
        for(unsigned int i = 0; i < sz; i++) {
            if (p(storage[i])) return true;
        }
        return false;
    } 
    
    template<typename Predicate>
    bool all(Predicate p) const {
        for(unsigned int i = 0; i < sz; i++) {
            if (!p(storage[i])) return false;
        }
        return true;
    }

    
    template<typename Predicate>
    bool none(Predicate p) const {
        return !any(p);
    }

    
    template<typename Predicate>
    Vector<T> filter(Predicate p) const {
        Vector<T> result;
        for(unsigned int i = 0; i < sz; i++) {
            if(p(storage[i])) {
                result.push_back(storage[i]);
            }
        }
        return result;
    }

    template <typename Function>
    Vector<T> map(Function f) const {
        Vector<T> result;

        for (unsigned int i = 0; i < sz; i++)         {
            result.push_back(f(storage[i]));
        }

        return result;
    }

    
    template <typename Function>
    void for_each(Function f) {
        for(unsigned int i = 0; i < sz; i++) {
            f(storage[i]);
        }
    }

private:
    void resize() {
        if (sz == cap) {
            unsigned int newCapacity = (cap * 3) / 2 + 1;
            T* newStorage = new T[newCapacity];
            for(unsigned int i = 0; i < sz; i++) {
                newStorage[i] = storage[i];
            }
            delete [] storage;
            storage = newStorage;
            cap = newCapacity;
        }
    }

    void quicksort(int low, int high) {
        if(low >= high) return;
        
        int pivotIndex = partition(low, high);

        quicksort(low, pivotIndex - 1);
        quicksort(pivotIndex + 1, high);
    }

    int partition(int low, int high) {
        T pivot = storage[high];
        int border = low;

        for (int i = low; i < high; i++) {
            if (storage[i] < pivot) {
                swap(border, i);
                border++;
            }
        }

        swap(border, high);
        return border;
    }

public:
    
    void append(const Vector<T> &other) {
        unsigned int originalSize = other.size();
        
        for (unsigned int i = 0; i < originalSize; i++) {
            push_back(other[i]);
        }
    }

    
    Vector<T> slice(unsigned int from, unsigned int to) const {
        Vector<T> result;
        for (unsigned int i = from; i < to; i++) {
            result.push_back(storage[i]);
        }
        return result;
    }

    
    Vector<T>& operator=(const Vector<T> &other) {
        if (this == &other) {
            return *this;  
        }

        delete[] storage;
    
        sz = other.sz;
        cap = other.cap;
    
        storage = new T[cap];
    
        for(unsigned int i = 0; i < sz; i++) {
            storage[i] = other.storage[i];
        }
    
        return *this;
    }


public:
    void print() const {
        cout << "{";
        for(unsigned int i = 0; i < sz; i++) {
            cout << storage[i] << " ";
        }
        cout << "}" << endl;
    }

};

#endif