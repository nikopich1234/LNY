#ifndef LIST_H
#define LIST_H

#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int key;
    Node* next;
};


void push(Node* &head, int key);
int show(Node* &head);
void printStack(Node* &head);
void pop(Node* &head);

void enqueue(Node* &front, Node* &rear, int val);
void dequeue(Node* &front, Node* &rear);
int front_val(Node* &front);
void printQueue(Node* &front);

#endif