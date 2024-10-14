#ifndef LIST_HPP
#define LIST_HPP

#include <iostream>

namespace Prog2 {
    template <typename T>
    class List {
        private:
            struct Node {
                T &_data;
                Node *_prev;
                Node *_next;

                explicit Node(T &value) : _data(value), _prev(nullptr), _next(nullptr) {}
                
            };

            Node *_head;
            Node *_tail;
            size_t _size;

        public:
            List() : _head(nullptr), _tail(nullptr), _size(0) {};
            ~List();
            //List (const List &other);
            void clean();
            void push_back(T &value);
            //void push_back(const T &value);
            size_t size() const {return _size; };
            T &find(size_t index) const;
            void erase(size_t index);
            void insert(T &value, size_t index);
            T &begin() const;
            T &end() const;
            List<T> &operator=(const List<T>& other);
    };

    // template <typename T>
    // List<T>::List (const List &other) {
    //     _size = other._size;
    
    // }

    template <typename T>
    void List<T>::push_back(T &value) {
        Node *newN = new Node(value);
        if (_head == nullptr)
            _head = _tail = newN;
        else {
            _tail->_next = newN;
            newN->_prev = _tail;
            _tail = newN;
        }
        _size++;
    }

    // template <typename T>
    // void List<T>::push_back(const T &value) {
    //     T &new_v = value;
    //     Node *newN = new Node(new_v);
    //     if (_head == nullptr)
    //         _head = _tail = newN;
    //     else {
    //         _tail->_next = newN;
    //         newN->_prev = _tail;
    //         _tail = newN;
    //     }
    //     _size++;
    // }

    template <typename T>
    List<T>::~List() {
        clean();
    }

    template <typename T>
    void List<T>::clean() {
        while(_head) {
            Node *ptr = _head;
            _head = _head->_next;
            delete ptr;
            --_size;
        }
        _head = nullptr;
        _tail = nullptr;
    }

    template <typename T>
    T &List<T>::find(size_t index) const {
        Node *res = _head;
        for (size_t i = 0; i < index; i++)
            res = res->_next;
        return res->_data;
    }

    template <typename T>
    void List<T>::erase(size_t index) {
        Node *ptr = _head;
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
            ptr = ptr->_next;

        if (ptr->_prev != nullptr)
            (ptr->_prev)->_next = ptr->_next;
        if (ptr->_next != nullptr)
            (ptr->_next)->_prev = ptr->_prev;

        if (ptr == _head)
            _head = _head->_next;
        if (ptr == _tail)
            _tail = _tail->_prev;
        //}
        delete ptr;
        --_size;
    }

    template <typename T>
    void List<T>::insert(T &value, size_t index) {
        Node *ptr = _head;
        for (size_t i = 0; i < index; i++)
            ptr = ptr->_next;
        Node *ins = new Node(value);
        ins->_next = ptr;
        ins->_prev = ptr->_prev;
        if (ptr->_prev != nullptr)
            (ptr->_prev)->_next = ins;
        ptr->_prev = ins;
        _size++;
    }

    template <typename T>
    T &List<T>::begin() const {
        return _head->_data;
    }

    template <typename T>
    T &List<T>::end() const {
        return _tail->_data;
    }

    template <typename T>
    List<T> &List<T>::operator=(const List<T>& other) {
        clean();
        _size = other._size;
        Node *ptr = other._head;
        for (size_t i = 0; i < _size; i++)
        {
            push_back(ptr->_data);
            ptr = ptr->_next;
        }
        return *this;
    }
}
#endif