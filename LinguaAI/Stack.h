#pragma once
#include <iostream>
#include "Word.h"
using namespace std;

class SNode {
public:
    UndoRecord data;
    SNode* next;

    SNode(UndoRecord data) {
        this->data = data;
        this->next = nullptr;
    }
};

class Stack {
private:
    SNode* top;
public:
    Stack() {
        top = nullptr;
    }
    bool isEmpty() {
        return top == nullptr;
    }
    void push(UndoRecord x) {
        SNode* t = new SNode(x);
        t->next = top;
        top = t;
    }
    UndoRecord pop() {
        UndoRecord x;
        if (isEmpty()) {
            cout << "Stack is Empty" << endl;
        }
        else {
            SNode* t = top;
            x = top->data;
            top = top->next;
            delete t;
        }
        return x;
    }
};
