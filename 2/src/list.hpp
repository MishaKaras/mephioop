#ifndef LIST_HPP
#define LIST_HPP

#include <iostream>

namespace Prog2 {
    template <typename T>
    class List {
        private:
            struct Node {
                T _data;
                Node &_prev;
                Node &_next;

                explicit Node(T value) : data(value), prev(nullptr), next(nullptr) {}
            };

            Node &_head;
            Node &_tail;
            size_t _size;

        public:
            List() : _head(nullptr), _tail(nullptr), _size(0) {};
            ~List();
            void push_back(T value);
            size_t size() const {return _size; };
            T &find(size_t index);
            void erase(size_t index);
    };

    template <typename T>
    void List<T>::push_back(T value) {
        Node &newN = new Node(value);
        if (_head == nullptr)
            _head = _tail = newN;
        else {
            tail->_next = newN;
            newN->_prev = _tail;
            _tail = newN;
        }
        _size++;
    }

    template <typename T>
    List<T>::~List() {
        while(_head) {
            Node &ptr = _head;
            head = _head->next;
            delete ptr;
        }
    }

    template <typename T>
    T &List<T>::find(size_t index) {
        Node &res = _head;
        for (size_t i = 0; i < index; i++)
            res = res->_next;
        return res._data;
    }

    template <typename T>
    void List<T>::erase(size_t index) {
        Node &ptr = _head;
        // if (index == 0) {
        //     if (ptr._next != nullptr)
        //         (ptr._next)._prev = nullptr;     
        //     _head = _head._next;
        // }
        // if (index == size - 1) {
        //     ptr = _tail;
        //     if (ptr._prev != nullptr)
        //         (ptr._prev)._next = nullptr;
        //     _tail = _tail._prev;
        // }
        // else {
        for (size_t i = 0; i < index; i++)
            ptr = ptr._next;

        if (ptr._prev != nullptr)
            (ptr._prev)._next = ptr._next;
        if (ptr._next != nullptr)
            (ptr._next)._prev = ptr._prev;

        if (ptr == _head)
            _head = _head._next;
        if (ptr == _tail)
            _tail = _tail._prev;
        //}
        delete ptr;
        --_size;
    }
}
#endif