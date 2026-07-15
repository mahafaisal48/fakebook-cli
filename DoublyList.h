#pragma once

#include<iostream>
#include<stdexcept>
using namespace std;
template <typename T>
class DoublyList {
private:
    struct Node {
        T     data;
        Node* prev;
        Node* next;
        Node(const T& value, Node* p = nullptr, Node* n = nullptr)
            : data(value), prev(p), next(n) {
        }
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    int   sz = 0;

public:
    class Iterator
    {
    private:
        Node* current = nullptr;
        friend class DoublyList<T>;
    public:
        Iterator(Node* ptr)
        {
            current = ptr;
        }

        T& operator*()
        {
            return current->data;
        }

        Iterator& operator++()
        {
            current = current->next;
            return *this;
        }
        Iterator operator++(int)
        {
            Iterator temp(current);
            current = current->next;
            return temp;
        }

        Iterator& operator--()    // Backward
        {
            current = current->prev;
            return *this;
        }
        Iterator operator--(int)
        {
            Iterator temp(current);
            current = current->prev;
            return temp;
        }

        bool operator==(const Iterator& other) const
        {
            return current == other.current;
        }
        bool operator!=(const Iterator& other) const
        {
            if (*this == other)
                return false;
            return true;
        }
    };

    DoublyList()
    {
    }
    ~DoublyList()
    {
        while (head)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        sz = 0;
    }
    DoublyList(const DoublyList& other) :sz(other.sz)           // Deep copy O(n)
    {
        if (!other.head)
            throw out_of_range("Empty List Cannot be copied");
        head = new Node(other.head->data);

        Node* temp = head;
        Node* curr = other.head->next;
        while (curr)
        {
            Node* newNode = new Node(curr->data, temp, nullptr);
            temp->next = newNode;
            temp = newNode;
            curr = curr->next;
        }
        tail = temp;
    }
    DoublyList& operator=(const DoublyList& other)  // Copy assign O(n)
    {
        if (this == &other)
            return *this;
        while (head)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        sz = other.sz;
        if (!other.head)
            return *this;
        head = new Node(other.head->data);
        Node* curr1 = head;
        Node* curr2 = other.head->next;
        while (curr2)
        {
            Node* temp = new Node(curr2->data, curr1, nullptr);
            curr1->next = temp;
            curr1 = temp;
            curr2 = curr2->next;
        }
        tail = curr1;
        return *this;
    }

    bool empty() const
    {
        if (head == nullptr)
            return true;
        else
            return false;
    }
    int size() const
    {
        return sz;
    }

    T& front()
    {
        return *Iterator(head);
    }
    const T& front() const
    {
        return *Iterator(head);
    }

    T& back()
    {
        return *Iterator(tail);
    }
    const T& back() const
    {
        return *Iterator(tail);
    }

    T& operator[](int i)
    {
        if (i >= sz)
            throw out_of_range("Index out of range");
        if (!head)
            throw out_of_range("List empty");
        Node* temp = head;
        for (int j = 0; j < i; j++)
            temp = temp->next;
        return temp->data;
    }
    const T& operator[](int i) const
    {
        if (i >= sz)
            throw out_of_range("Index out of range");
        if (!head)
            throw out_of_range("List empty");
        Node* temp = head;
        for (int j = 0; j < i; j++)
            temp = temp->next;
        return temp->data;
    }

    void push_front(const T& value)
    {
        if (head)
        {
            Node* temp = new Node(value, nullptr, head);
            head->prev = temp;
            head = temp;
            sz++;
        }
        else
        {
            Node* temp = new Node(value);
            head = temp;
            tail = temp;
            sz++;
        }
    }
    void push_back(const T& value)
    {
        if (tail)
        {
            Node* temp = new Node(value, tail, nullptr);
            tail->next = temp;
            tail = temp;
            sz++;
        }
        else
        {
            Node* temp = new Node(value);
            head = temp;
            tail = temp;
            sz++;
        }
    }
    void pop_front()
    {
        if (head && head == tail)
        {
            Node* temp = head;
            head = nullptr;
            delete temp;
            tail = nullptr;
            sz--;
        }
        else if (head)
        {
            Node* temp = head;
            head = head->next;
            head->prev = nullptr;
            delete temp;
            sz--;
        }
        else
            throw out_of_range("Empty List");
    }
    void pop_back()
    {
        if (tail && head == tail)
        {
            Node* temp = tail;
            tail = nullptr;
            delete temp;
            head = nullptr;
            sz--;
        }
        else if (tail)
        {
            Node* temp = tail;
            tail = tail->prev;
            tail->next = nullptr;
            delete temp;
            sz--;
        }
        else
            throw out_of_range("Empty List");
    }

    void insert_at(Iterator pos, const T& value)
    {
        if (!pos.current->prev)
        {
            push_front(value);
            return;
        }
        if (!pos.current->next)
        {
            push_back(value);
            return;
        }
        Node* temp = new Node(value);
        temp->prev = pos.current->prev;
        pos.current->prev->next = temp;
        pos.current->prev = temp;
        temp->next = pos.current;
        sz++;
    }
    void erase_at(Iterator pos)
    {
        if (!head)
            throw out_of_range("Empty list");
        if (pos.current->prev == nullptr)
        {
            pop_front();
            return;
        }
        if (pos.current->next == nullptr)
        {
            pop_back();
            return;
        }
        Node* temp = pos.current;
        pos.current->prev->next = pos.current->next;
        temp->next->prev = temp->prev;
        sz--;
        delete temp;
    }

    Iterator begin() const
    {
        return Iterator(head);
    }
    Iterator end() const
    {
        return Iterator(nullptr);
    }
    Iterator rbegin() const
    {
        return Iterator(tail);
    }
    Iterator rend() const
    {
        return Iterator(nullptr);
    }
    void clear()
    {
        Node* temp = head;
        while (temp)
        {
            Node* nxt = temp->next;
            delete temp;
            temp = nxt;
        }
        head = nullptr;
        tail = nullptr;
        sz = 0;
    }
};