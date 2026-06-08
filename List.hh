#ifndef LIST_HH
#define LIST_HH

#include <iostream>
using namespace std;

template <typename T>
class List {
private:
    class Node {
    private:
        T data;
        Node *prev;
        Node *next;

    public:
        Node() {
            data = T();
            next = nullptr;
            prev = nullptr;
        }

        Node(const T &d) {
            data = d;
            next = nullptr;
            prev = nullptr;
        }

        Node *getNext() const {
            return next;
        }

        void setNext(Node *n) {
            next = n;
        }

        Node *getPrev() const {
            return prev;
        }

        void setPrev(Node *p) {
            prev = p;
        }

        const T &getData() const {
            return data;
        }

        T &getData() {
            return data;
        }

        void setData(const T &d) {
            data = d;
        }
    };
        
    Node *first;
    Node *last;
    unsigned int sz;

public:
    List() {
        first = nullptr;
        last = nullptr;
        sz = 0;
    }

    ~List() {
        Node *temp = nullptr;
        while (first != nullptr) {
            temp = first;
            first = first->getNext();
            delete temp;
        }
        last = nullptr;
        sz = 0;
    }

    List(const List<T> &other) {
        first = nullptr;
        last = nullptr;
        sz = 0;

        Node *current = other.first;
        while (current != nullptr) {
            push_back(current->getData());
            current = current->getNext();
        }
    }

    unsigned int size() const {
        return sz;
    }

    bool empty() const {
        return first == nullptr && last == nullptr;
    }

    void push_front(const T &elem) {
        Node *newNode = new Node(elem);
        if (!empty()) {
            newNode->setNext(first);
            first->setPrev(newNode);
            first = newNode;
        } else {
            first = newNode;
            last = newNode;
        }
        sz ++;
    }

    void push_back(const T &elem) {
        Node *newNode = new Node(elem);
        if (!empty()) {
            last->setNext(newNode);
            newNode->setPrev(last);
            last = newNode;
        }  else {
            first = newNode;
            last = newNode;
        }
        sz++;
    }

    void pop_front() {
        if (sz == 1) {
            delete first;
            first = nullptr;
            last = nullptr;
            sz = 0;
        } else {
            Node *temp = first;
            first = first->getNext();
            first->setPrev(nullptr);
            delete temp;
        }
        sz--;
    }

    void pop_back() {
        if (sz == 1) {
            delete last;
            first = nullptr;
            last = nullptr;
            sz = 0;
        } else {
            Node *temp = last;
            last = last->getPrev();
            last->setNext(nullptr);
            delete temp;
            sz--;
        }
    }

    const T& front() const {
        return first->getData();
    }

    T& front() {
        return first->getData();
    }

    const T& back() const {
        return last->getData();
    }

    T& back() {
        return last->getData();
    }

    void clear() {
        while (!empty()) {
            pop_front();
            sz = 0;
        }
    }

    void insert(unsigned int pos, const T& elem) {
        if (pos == 0) {
            push_front(elem);
            return;
        }

        if (pos == sz) {
            push_back(elem);
            return;
        }

        Node *current = first;
        for (unsigned int i = 0; i < pos; i++) {
            current = current->getNext();
        }

        Node *newNode = new Node(elem);
        newNode->setNext(current);
        newNode->setPrev(current->getPrev());

        current->getPrev()->setNext(newNode);
        current->setPrev(newNode);

        sz++;
    }

    void erase(unsigned int pos) {
        if (pos == 0) {
            pop_front();
            return;
        }

        if (pos == sz - 1) {
            pop_back();
            return;
        }

        Node *current = first;

        for (unsigned int i = 0; i < pos; i++) {
            current = current->getNext();
        }

        current->getPrev()->setNext(current->getNext());
        current->getNext()->setPrev(current->getPrev());

        delete current;
        sz--;
    }

    void erase(unsigned int from, unsigned int to) {
        if (from == to) return;

        Node *start = first;
        for (unsigned int i = 0; i < from; i++) {
            start = start->getNext();
        }

        Node *end = start;
        for (unsigned int i = from; i < to; i++) {
            end = end->getNext();
        }

        if (start->getPrev() != nullptr) {
            start->getPrev()->setNext(end);
        }
        else {
            first = end;
        }

        if (end != nullptr) {
            end->setPrev(start->getPrev());
        }
        else {
            last = start->getPrev();
        }

        Node *current = start;
        while (current != end) {
            Node *temp = current;
            current = current->getNext();
            delete temp;
        }

        sz -= (to - from);
    }

    void remove(const T &elem) {
        Node *current = first;

        while (current != nullptr)
        {
            if (current->getData() == elem)
            {
                if (current == first)
                {
                    pop_front();
                    return;
                }

                if (current == last)
                {
                    pop_back();
                    return;
                }

                current->getPrev()->setNext(current->getNext());
                current->getNext()->setPrev(current->getPrev());
                delete current;
                sz--;
                return;
            }
            current = current->getNext();
        }
    }

    void remove_all(const T &elem) {
        Node *current = first;

        while (current != nullptr)
        {
            Node *next = current->getNext();

            if (current->getData() == elem)
            {

                if (current == first)
                {
                    first = current->getNext();
                    if (first != nullptr)
                    {
                        first->setPrev(nullptr);
                    }
                    else
                    {
                        last = nullptr;
                    }
                }
            }

            else if (current == last)
            {
                last = current->getPrev();
                last->setNext(nullptr);
            }

            else
            {
                current->getPrev()->setNext(current->getNext());
                current->getNext()->setPrev(current->getPrev());
            }

            delete current;
            sz--;
        }

        current = next;
    }

    bool contains(const T &elem) const {
        Node *current = first;

        while (current != nullptr) {
            if (current->getData() == elem) {
                return true;
            }
            current = current->getNext();
        }

        return false;
    }

    int find(const T &elem) const
    {
        Node *current = first;
        int index = 0;

        while (current != nullptr)
        {
            if (current->getData() == elem)
            {
                return index;
            }
            current = current->getNext();
            index++;
        }

        return -1;
    }

    int count(const T &elem) const
    {
        Node *current = first;
        int counter = 0;

        while (current != nullptr)
        {
            if (current->getData() == elem)
            {
                counter++;
            }
            current = current->getNext();
        }

        return counter;
    }

    void replace(const T &oldVal, const T &newVal)
    {
        Node *current = first;

        while (current != nullptr)
        {
            if (current->getData() == oldVal)
            {
                current->setData(newVal);
                return;
            }
            current = current->getNext();
        }
    }

    void replace_all(const T &oldVal, const T &newVal)
    {
        Node *current = first;

        while (current != nullptr)
        {
            if (current->getData() == oldVal)
            {
                current->setData(newVal);
            }
            current = current->getNext();
        }
    }

    void append(const List<T> &other)
    {
        if (this == &other)
        {
            List<T> temp(other);
            append(temp);
            return;
        }

        Node *current = other.first;

        while (current != nullptr)
        {
            push_back(current->getData());
            current = current->getNext();
        }
    }

    List<T> &operator=(const List<T> &other)
    {
        if (this == &other)
        {
            return *this;
        }

        clear();

        Node *current = other.first;
        while (current != nullptr)
        {
            push_back(current->getData());
            current = current->getNext();
        }

        return *this;
    }

    void reverse() {
        Node *current = first;
        Node *temp = nullptr;

        while (current != nullptr) {
            temp = current->getNext();

            current->setNext(current->getPrev());
            current->setPrev(temp);

            current = temp;
        }

        temp = first;
        first = last;
        last = temp;
    }

    void sort() {
        if (sz <= 1) return;
        first = mergeSort(first);
        
        last = first;
        while (last != nullptr && last->getNext() != nullptr) {
            last = last->getNext();
        }
    }

    template <typename function>
    List<T> map(function func) const {
        List<T> result;
        Node *temp = first;

        while (temp != nullptr) {

            T f_temp = func(temp->getData());
            result.push_back(f_temp);
            temp = temp->getNext();
        }
        return result;
    }

    template <typename function>
    void for_each(function func) {
        Node* current = first;

        while (current != nullptr) {
            func(current->getData());
            current = current->getNext();
        }
    }

    void print() const {
        cout << "{";
        Node *current = first;
        while (current != nullptr) {
            cout << current->getData();
            if (current->getNext() != nullptr) {
                cout << " ";
            }
            current = current->getNext();
        }
        cout << "}" << endl;
    }

private:
    Node *mergeSort(Node *head) {
        if (head == nullptr || head->getNext() == nullptr) {
            return head;
        }

        Node *middle = findMiddle(head);
        Node *secondHalf = middle->getNext();

        middle->setNext(nullptr);
        if (secondHalf != nullptr) {
            secondHalf->setPrev(nullptr);
        }

        Node *left = mergeSort(head);
        Node *right = mergeSort(secondHalf);

        return merge(left, right);
    }

    Node *merge(Node *left, Node *right) {
        if (left == nullptr) return right;
        if (right == nullptr) return left;
        
        Node* result = nullptr;
        
        if (left->getData() <= right->getData()) {
            result = left;
            result->setNext(merge(left->getNext(), right));
        } else {
            result = right;
            result->setNext(merge(left, right->getNext()));
        }
        
        if (result->getNext() != nullptr) {
            result->getNext()->setPrev(result);
        }
        result->setPrev(nullptr);
        
        return result;
    }

    Node *findMiddle(Node *head) {
        if (head == nullptr) {
            return nullptr;
        }

        Node *slow = head;
        Node *fast = head->getNext();

        while (fast != nullptr && fast->getNext() != nullptr) {
            slow = slow->getNext();
            fast = fast->getNext()->getNext();
        }

        return slow;
    }
};
#endif