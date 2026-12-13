#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include "Session.h"
using namespace std;


struct Queue {

    struct Node {
        Attendee data;
        Node* next;

        
        Node(Attendee a, Node* n = nullptr) {
            data = a;
            next = n;
        }
    };

    Node* frontNode; 
    Node* rearNode; 
    int count;       
    int capacity;   

    
    Queue(int maxCapacity = 100) {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
        if (maxCapacity > 0) {
            capacity = maxCapacity;
        } else {
            capacity = 100; 
        }
    }

   
    void setCapacity(int maxCapacity) {
        if (maxCapacity > 0) {
            capacity = maxCapacity;
        }
    }

    ~Queue() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }

 
    bool isEmpty() {
        return frontNode == nullptr;
    }

    bool isFull() {
        return count >= capacity;
    }

    int size() {
        return count;
    }

    
    void enqueue(Attendee a) {
        if (isFull()) {
            cout << "Queue is full!\n";
            return;
        }
        Node* newNode = new Node(a);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

   
    Attendee dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return Attendee(); 
        }
        Node* temp = frontNode;
        Attendee person = temp->data;
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr; 
        }
        delete temp;
        count--;
        return person;
    }

 
    Attendee front() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return Attendee();
        }
        return frontNode->data;
    }

    
   void display() {
    if (isEmpty()) {
        cout << "Queue is empty.\n";
        return;
    }
    for (Node* cur = frontNode; cur != nullptr; cur = cur->next) {
        cur->data.printInfo();
    }
}

};

#endif