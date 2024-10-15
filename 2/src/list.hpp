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
            class Iterator {
                private:
                    Node *_current;
                public:
                    explicit Iterator(Node *node) : _current(node) {}
                    
                    T& operator*() {
                        return _current->_data;
                    }

                    Iterator& operator++() {        // Prefix increment
                        if (_current)
                            _current = _current->_next;
                        return *this;
                    }

                    Iterator operator++(int) {        // Prefix increment
                        Iterator temp = *this;
                        if (_current)
                            _current = _current->_next;
                        return temp;
                    }

                    Iterator& operator--() {        // Prefix decrement
                        if (_current)
                            _current = _current->_prev;
                        return *this;
                    }

                    Iterator operator--(int) {        // Prefix decrement
                        Iterator temp = *this;
                        if (_current)
                            _current = _current->_prev;
                        return temp;
                    }

                    bool operator!=(const Iterator &other) const {
                        return _current != other._current;
                    }

                    bool operator==(const Iterator &other) const {
                        return _current == other._current;
                    }

                    Iterator& operator+=(int n) {        // Prefix increment
                        for (size_t i = 0; i < n; ++i) {
                            if (_current)
                                _current = _current->_next;
                            else
                                return nullptr;
                        }
                        return *this;
                    }

                    Iterator& operator-=(int n) {        // Prefix increment
                        for (size_t i = 0; i < n; ++i) {
                            if (_current)
                                _current = _current->_prev;
                            else
                                return nullptr;
                        }
                        return *this;
                    }

                    Iterator operator+(int n) {
                        Iterator temp = *this;
                        for (size_t i = 0; i < n; i++)
                        {
                            if (temp._current)
                                temp._current = temp._current->_next;
                            else
                                return nullptr;
                        }
                        return temp;
                    }

                    Iterator operator-(int n) {
                        Iterator temp = *this;
                        for (size_t i = 0; i < n; i++)
                        {
                            if (temp._current)
                                temp._current = temp._current->_prev;
                            else
                                return nullptr;
                        }
                        return temp;
                    }

                    bool operator==(const Iterator &other) {
                        bool res = false;
                        if (other._current == (*this)._current)
                            res = true;
                        return res;
                    }

                    bool operator!=(const Iterator &other) {
                        bool res = false;
                        if (other._current != (*this)._current)
                            res = true;
                        return res;
                    }

                    size_t operator-(const Iterator &other) {
                        Iterator temp = *this;
                        size_t res = 0;
                        while (temp._current)
                        {
                            if (temp == other)
                                return res;
                            res++;
                            temp._current = temp._current->_next;
                        }
                        temp = *this;
                        res = 0;
                        while (temp._current)
                        {
                            if (temp == other)
                                return res;
                            res--;
                            temp._current = temp._current->_prev;
                        }
                    }

                    bool operator<(const Iterator &other) {
                        if ((*this) - other < 0)
                            return true;
                        return false;
                    }

                    bool operator<=(const Iterator &other) {
                        if ((*this) - other <= 0)
                            return true;
                        return false;
                    }

                    bool operator>(const Iterator &other) {
                        if ((*this) - other > 0)
                            return true;
                        return false;
                    }

                    bool operator>=(const Iterator &other) {
                        if ((*this) - other >= 0)
                            return true;
                        return false;
                    }
            };

            List() : _head(nullptr), _tail(nullptr), _size(0) {};
            ~List();
            void clean();
            void push_back(T &value);
            size_t size() const {return _size; };
            T &find(size_t index) const;
            void erase(size_t index);
            void insert(T &value, size_t index);
            T &begin() const; // Убрать
            T &end() const; // Убрать
            List<T> &operator=(const List<T>& other);

            Iterator begin() {
                return Iterator(_head);
            }
            Iterator end() {
                return Iterator(nullptr);
            }
    };

    template <typename T>
    void List<T>::push_back(T &value) {
        Node *newN_ptr = new Node(value);
        if (_head == nullptr)
            _head = _tail = newN_ptr;
        else {
            _tail->_next = newN_ptr;
            newN_ptr->_prev = _tail;
            _tail = newN_ptr;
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
        Node *ptr = other._head;
        for (size_t i = 0; i < other._size; i++)
        {
            push_back(ptr->_data);
            ptr = ptr->_next;
        }
        _size = other._size;
        return *this;
    }
}
#endif