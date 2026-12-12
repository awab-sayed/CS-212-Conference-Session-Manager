#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include <iostream>
#include <string>
#include "Session.h"
using namespace std;



struct LinkedList
{
    
    struct Node
    {
        Session data;
        Node* next;

        Node(Session s)
        {
            data = s;
            next = nullptr;
        }
    };

    Node* head;
    Node* tail;   
    int size;


   
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }


    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;


 
    int getSize()
    {
        return size;
    }


    bool empty()
    {
        return head == nullptr;
    }



    Session* search(int id)
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.sessionID == id)
                return &temp->data;
            temp = temp->next;
        }

        return nullptr;
    }


  
    bool exists(int id)
    {
        return search(id) != nullptr;
    }


    bool pushFront(Session s)
    {
        if (exists(s.sessionID))
            return false;

        Node* newNode = new Node(s);

        newNode->next = head;
        head = newNode;

        if (tail == nullptr)
            tail = newNode;

        size++;
        return true;
    }



    bool pushBack(Session s)
    {
        if (exists(s.sessionID))
            return false;

        Node* newNode = new Node(s);

        if (empty())
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        size++;
        return true;
    }


    bool popFront()
    {
        if (empty())
            return false;

        Node* temp = head;
        head = head->next;

        if (head == nullptr)
            tail = nullptr;

        delete temp;
        size--;
        return true;
    }



    bool popBack()
    {
        if (empty())
            return false;

        if (head->next == nullptr)
        {
            delete head;
            head = tail = nullptr;
            size--;
            return true;
        }

        Node* current = head;

        while (current->next != tail)
        {
            current = current->next;
        }

        delete tail;
        tail = current;
        tail->next = nullptr;

        size--;
        return true;
    }


  
    bool insert(int index, Session s)
    {
        if (index < 0 || index > size)
            return false;

        if (exists(s.sessionID))
            return false;

        if (index == 0)
            return pushFront(s);

        if (index == size)
            return pushBack(s);

        Node* newNode = new Node(s);
        Node* current = head;

        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;

        size++;
        return true;
    }


  
    bool erase(int index)
    {
        if (index < 0 || index >= size)
            return false;

        if (index == 0)
            return popFront();

        if (index == size - 1)
            return popBack();

        Node* current = head;

        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }

        Node* temp = current->next;
        current->next = temp->next;

        delete temp;
        size--;
        return true;
    }


    bool removeByID(int id)
    {
        if (empty())
            return false;

        if (head->data.sessionID == id)
            return popFront();

        Node* current = head;

        while (current->next != nullptr && current->next->data.sessionID != id)
        {
            current = current->next;
        }

        if (current->next == nullptr)
            return false; // not found

        Node* temp = current->next;

        if (temp == tail)
            tail = current;

        current->next = temp->next;

        delete temp;
        size--;
        return true;
    }


    int enroll(int id)
    {
        Session* s = search(id);

        if (s == nullptr)
            return 1;
        if (s->isCompleted)
            return 2;
        if (s->enrolledCount >= s->maxSeats)
            return 3;

        s->enrolledCount++;
        return 0;
    }


    bool cancelEnrollment(int id)
    {
        Session* s = search(id);

        if (s == nullptr || s->enrolledCount <= 0)
            return false;

        s->enrolledCount--;
        return true;
    }



    bool markCompleted(int id, Session& outCopy)
    {
        Session* s = search(id);

        if (s == nullptr || s->isCompleted)
            return false;

        s->isCompleted = true;
        outCopy = *s;
        return true;
    }


  bool updateSession(int id, string newTitle, string newSpeaker,
                       string newTimeSlot, int newMaxSeats)
    {
        Session* s = search(id);

        if (s == nullptr)
            return false;

        if (newMaxSeats < s->enrolledCount)
            return false; 

        s->title = newTitle;
        s->speaker = newSpeaker;
        s->timeSlot = newTimeSlot;
        s->maxSeats = newMaxSeats;
        return true;
    }

    
    void print()
    {
        if (empty())
        {
            cout << "No sessions scheduled.\n";
            return;
        }

        Node* temp = head;

        while (temp != nullptr)
        {
            temp->data.printInfo();
            temp = temp->next;
        }

        cout << "Total sessions: " << size << endl;
    }


    
    void printAvailable()
    {
        bool found = false;
        Node* temp = head;

        while (temp != nullptr)
        {
            if (!temp->data.isCompleted && temp->data.enrolledCount < temp->data.maxSeats)
            {
                temp->data.printInfo();
                found = true;
            }
            temp = temp->next;
        }

        if (!found)
            cout << "No sessions with available seats.\n";
    }


    
    void clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        size = 0;
    }


    ~LinkedList()
    {
        clear();
    }


    
    void bubbleSort()
    {
        for (int i = 0; i < size - 1; i++)
        {
            Node* current = head;

            for (int j = 0; j < size - i - 1; j++)
            {
                if (current->data.sessionID > current->next->data.sessionID)
                {
                    Session temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                }

                current = current->next;
            }
        }
    }
};

#endif