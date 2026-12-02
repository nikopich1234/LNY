#include "List.h"

void push(Node* &head, int key){
    Node* temp = new Node;
    temp->key = key;
    temp->next = head;
    head = temp;
}

void pop(Node* &head){
    if(head != nullptr){
        Node* temp = head;
        head = temp->next;
        delete temp;
    }
}

void printStack(Node* &head){
    if(head == nullptr){
        cout << "Stack is empty\n";
        return;
    }
    Node* temp = head;
    while(temp != nullptr){
        cout << "v" << temp->key << " ";
        temp = temp->next;
    }
}

int show(Node* &head){
    return head->key;
}

void enqueue(Node* &front, Node* &rear, int val){
    Node* temp = new Node;
    temp->key = val;
    temp->next = nullptr;
    if(front == nullptr){
        front = temp;
    }
    else{
        rear->next = temp;
    }
    rear = temp;
}

void dequeue(Node* &front, Node* &rear){
    if(front == nullptr){
        return;
    }
    Node* temp = front;
    front = temp->next;
    if(front == nullptr){
        rear = nullptr;
    }
    delete temp;
}

int front_val(Node* &front){
    return front->key;
}

void printQueue(Node* &front){
    if(front == nullptr){
        cout << "NULL";
        return;
    }
    Node* temp = front;
    while(temp != nullptr){
        cout << "v" << temp->key << " ";
        temp = temp->next;
    }

}