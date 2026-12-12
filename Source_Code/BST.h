#ifndef BST_H
#define BST_H

#include <iostream>
#include "Session.h"

using namespace std;
struct Node {
Session data;
Node* right;
Node* left;
Node(Session s){
    data=s;
    left = right =nullptr;
}
};
struct BST{
Node* root = nullptr;

    Node* insertSession(Node* current, Session sessionData) {
    if (current == nullptr) {
        Node* newnode = new Node(sessionData);
        current = newnode;
    }
    else if (sessionData.sessionID < current->data.sessionID) {
        current->left = insertSession(current->left, sessionData);
    }
    else if (sessionData.sessionID > current->data.sessionID) {
        current->right = insertSession(current->right, sessionData);
    }
    else {
        cout << "Duplicate Session ID (" << sessionData.sessionID << ") is not allowed.\n";
    }
    return current;
}

void insert(Session sessionData) {
    root = insertSession(root, sessionData);
}

   
   int countNodes(Node* current) {
    if (current == nullptr) {
        return 0;
    }

    int leftCount = countNodes(current->left);
    int rightCount = countNodes(current->right);
    int total = 1 + leftCount + rightCount;

    return total;
}
    int getSize() {
        return countNodes(root);
    }
void inOrderPrint(Node* currentNode) {
        if (currentNode == nullptr) return;
        inOrderPrint(currentNode->left);
        currentNode->data.printInfo();
        inOrderPrint(currentNode->right);
    }

    void preOrderPrint(Node* currentNode) {
        if (currentNode == nullptr) return;
        currentNode->data.printInfo();
        preOrderPrint(currentNode->left);
        preOrderPrint(currentNode->right);
    }

    void postOrderPrint(Node* currentNode) {
        if (currentNode == nullptr) return;
        postOrderPrint(currentNode->left);
        postOrderPrint(currentNode->right);
        currentNode->data.printInfo();
    }
Node* search(Node* current, int idForsession) {
    
    if (current == nullptr) {
        return nullptr;
    }

   
    if (current->data.sessionID == idForsession) {
        return current;
    }
    
    else if (idForsession < current->data.sessionID) {
        return search(current->left, idForsession);
    }
    
    else {
        return search(current->right, idForsession);
    }    
}
Node* search(int idForsession) {
    return search(root, idForsession);
}
Node* findMin(Node* current){
if(current == nullptr){
    return nullptr;
}
else if(current->left==nullptr){
    return current;
}
else {
    return findMin(current->left);
}
}
Node* findMax(Node* current){
if(current == nullptr){
    return nullptr;
}
else if(current->right == nullptr){
    return current;
}
else{
    return findMax(current->right);
}
}
Node* deleteSession(Node* current, int idForsession) {
  
    if (current == nullptr) {
        return nullptr;
    }

  
    if (idForsession < current->data.sessionID) {
        current->left = deleteSession(current->left, idForsession);
    }
    else if (idForsession > current->data.sessionID) {
        current->right = deleteSession(current->right, idForsession);
    }
    
    else {
   
        if (current->left == nullptr && current->right == nullptr) {
            delete current;
            return nullptr;
        }
        
        else if (current->left != nullptr && current->right == nullptr) {
            Node* temp = current->left;
            delete current;
            return temp;
        }
      
        else if (current->left == nullptr && current->right != nullptr) {
            Node* temp = current->right;
            delete current;
            return temp;
        }
      
        else {
            Node* max = findMax(current->left);
            current->data = max->data;
            current->left = deleteSession(current->left, max->data.sessionID);
        }
    }

    return current;
}


void remove(int idForsession) {
    root = deleteSession(root, idForsession);
}

    bool isEmpty() {
        return root == nullptr;
    }

   
    Node* getMin() {
        return findMin(root);
    }

    Node* getMax() {
        return findMax(root);
    }


    void clear(Node* current) {
        if (current == nullptr) {
            return;
        }
        clear(current->left);
        clear(current->right);
        delete current;
    }

    ~BST() {
        clear(root);
        root = nullptr;
    }
};
#endif