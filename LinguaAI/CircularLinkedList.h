#pragma once
#include <iostream>
#include <string>
#include "Word.h"
using namespace std;
class CNode {
public:
    Word* data;
    CNode* next;
    CNode(Word* data) {
        this->data = data;
        this->next = nullptr;
    }
};
class CircularLinkedList {
private:
    CNode* head;
public:
    CircularLinkedList() {
        head = nullptr;
    }
    ~CircularLinkedList() {
        if (head == nullptr) return;
        CNode* temp = head->next;
        while (temp != head) {
            CNode* n = temp->next;
            delete temp;
            temp = n;
        }
        delete head;
    }
    CNode* getHead() {      // used by the web layer to walk the deck
        return head;
    }
    void insert(Word* data) {
        CNode* newNode = new CNode(data);
        if (head == nullptr) {
            head = newNode;
            head->next = head;
        }
        else {
            CNode* temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->next = head;
        }
    }
    void flashcards() {
        if (head == nullptr) {
            cout << "List is empty" << endl;
            return;
        }
        CNode* temp = head;
        string input;
        while (true) {
            cout << endl << "Card: " << temp->data->text << endl;
            cout << "Type any letter + Enter to see the meaning (q = quit): ";
            cin >> input;
            if (input == "q") break;

            cout << "Meaning: " << temp->data->meaning << endl;
            cout << "Type any letter + Enter for the next card (q = quit): ";
            cin >> input;
            if (input == "q") break;

            temp = temp->next;
            if (temp == head) {
                cout << "(back at the first card - the list is circular)" << endl;
            }
        }
    }
};
