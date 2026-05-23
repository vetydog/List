#pragma once
#include <iostream>
using namespace std;

template <typename T>
class Node
{
public:
    T value;
    Node* next;

    Node(const T& value) : value(value), next(nullptr) {}
};

template <typename T>
class List
{
public:
    Node<T>* head;
    Node<T>* tail;

    List() : head(nullptr), tail(nullptr) {}

    ~List()
    {
        DeleteAll();
    }

    void AddToHead(const T& value)
    {
        Node<T>* nodePtr = new Node<T>(value);
        nodePtr->next = head;
        head = nodePtr;

        if (tail == nullptr)
            tail = head;
    }

    void AddToTail(const T& value)
    {
        Node<T>* nodePtr = new Node<T>(value);

        if (!head)
            head = tail = nodePtr;
        else
        {
            tail->next = nodePtr;
            tail = nodePtr;
        }
    }

    void DeleteFromHead()
    {
        if (!head) return;

        Node<T>* temp = head;
        head = head->next;

        if (!head) tail = nullptr;

        delete temp;
    }

    void DeleteFromTail()
    {
        if (!head) return;

        if (head == tail)
        {
            delete head;
            head = tail = nullptr;
            return;
        }

        Node<T>* cur = head;
        while (cur->next != tail)
            cur = cur->next;

        delete tail;
        tail = cur;
        tail->next = nullptr;
    }

    void DeleteAll()
    {
        while (head)
            DeleteFromHead();
    }

    void Show() const
    {
        Node<T>* cur = head;
        while (cur)
        {
            cout << cur->value << " ";
            cur = cur->next;
        }
        cout << endl;
    }


    void InsertAt(int pos, const T& value)
    {
        if (pos <= 0 || !head)
        {
            AddToHead(value);
            return;
        }

        Node<T>* cur = head;

        for (int i = 0; i < pos - 1 && cur->next; i++)
            cur = cur->next;

        Node<T>* node = new Node<T>(value);
        node->next = cur->next;
        cur->next = node;

        if (!node->next)
            tail = node;
    }


    void DeleteAt(int pos)
    {
        if (!head || pos < 0) return;

        if (pos == 0)
        {
            DeleteFromHead();
            return;
        }

        Node<T>* cur = head;

        for (int i = 0; i < pos - 1 && cur->next; i++)
            cur = cur->next;

        if (!cur->next) return;

        Node<T>* temp = cur->next;
        cur->next = temp->next;

        if (temp == tail)
            tail = cur;

        delete temp;
    }

    int Find(const T& value) const
    {
        Node<T>* cur = head;
        int pos = 0;

        while (cur)
        {
            if (cur->value == value)
                return pos;

            cur = cur->next;
            pos++;
        }

        return -1;
    }

    int FindAndReplace(const T& oldVal, const T& newVal)
    {
        Node<T>* cur = head;
        int count = 0;

        while (cur)
        {
            if (cur->value == oldVal)
            {
                cur->value = newVal;
                count++;
            }
            cur = cur->next;
        }

        return (count > 0 ? count : -1);
    }

    void Reverse()
    {
        Node<T>* prev = nullptr;
        Node<T>* cur = head;
        Node<T>* next = nullptr;

        tail = head;

        while (cur)
        {
            next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }

        head = prev;
    }
};
