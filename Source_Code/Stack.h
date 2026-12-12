
#ifndef STACK_H
#define STACK_H

#include <iostream>
#include "Session.h"
using namespace std;


struct Stack {

    struct Node {
        Session data;
        Node* next;

        Node(Session s, Node* n = nullptr) {
            data = s;
            next = n;
        }
    };

    Node* topNode;  
    int count;      
    int capacity;   

    
    Stack(int maxCapacity = 100) {
        topNode = nullptr;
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

    ~Stack() {
        while (topNode != nullptr) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
        count = 0;
    }

   
    bool isEmpty() {
        return topNode == nullptr;
    }

   
    bool isFull() {
        return count >= capacity;
    }


    int size() {
        return count;
    }

   
    void push(Session s) {
        if (isFull()) {
            cout << "Stack is full!\n";
            return;
        }
        topNode = new Node(s, topNode);
        count++;
    }

    
    Session pop() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return Session();
        }
        Node* temp = topNode;
        Session removedSession = temp->data;
        topNode = topNode->next;
        delete temp;
        count--;
        return removedSession;
    }

    
    Session peek() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return Session();
        }
        return topNode->data;
    }

  
    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        for (Node* cur = topNode; cur != nullptr; cur = cur->next) {
            cur->data.printInfo();
        }
    }
};

#endif