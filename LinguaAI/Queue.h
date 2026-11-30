#pragma once
#include <iostream>
#include "Word.h"
using namespace std;

class Queue {
private:
    int size;
    int front;
    int rear;
    Word** Q;

public:
    Queue(int size) {
        this->size = size;
        front = rear = 0;
        Q = new Word * [this->size];
    }
    ~Queue() {
        delete[] Q;
    }
    void enqueue(Word* x) {
        if (isFull()) {
            cout << "Queue is Full" << endl;
        }
        else {
            rear = (rear + 1) % size;
            Q[rear] = x;
        }
    }
    Word* dequeue() {
        Word* x = nullptr;
        if (isEmpty()) {
            cout << "Queue is Empty" << endl;
        }
        else {
            front = (front + 1) % size;
            x = Q[front];
        }
        return x;
    }
    void display() {
        if (isEmpty()) {
            cout << "Queue is Empty" << endl;
        }
        else {
            int i = (front + 1) % size;
            do {
                cout << Q[i]->text << " ";
                i = (i + 1) % size;
            } while (i != (rear + 1) % size);
            cout << endl;
        }
    }
    bool isFull() {
        return (rear + 1) % size == front;
    }
    bool isEmpty() {
        return front == rear;
    }
};
