#pragma once
#include <iostream>
#include <string>
#include "Word.h"
using namespace std;

class HNode {
public:
    Word* data;
    HNode* next;
    HNode(Word* x) {
        data = x;
        next = nullptr;
    }
};
class HashTable {
private:
    HNode* HT[10];
    int hash(string key) {
        int sum = 0;
        for (int i = 0; i < key.length(); i++) {
            sum = sum + key[i];
        }
        return (sum % 10 + 10) % 10;
    }
    void SortedInsert(HNode*& H, Word* x) {
        HNode* t = new HNode(x);
        if (H == nullptr || H->data->text >= x->text) {
            t->next = H;
            H = t;
        }
        else {
            HNode* p = H;
            HNode* q = nullptr;
            while (p != nullptr && p->data->text < x->text) {
                q = p;
                p = p->next;
            }
            t->next = q->next;
            q->next = t;
        }
    }
    HNode* Search(HNode* p, string key) {
        while (p != nullptr) {
            if (key == p->data->text) {
                return p;
            }
            p = p->next;
        }
        return nullptr;
    }
    void DeleteNode(HNode*& H, string key) {
        HNode* p = H;
        HNode* q = nullptr;
        while (p != nullptr && p->data->text != key) {
            q = p;
            p = p->next;
        }
        if (p == nullptr) {
            return;
        }
        if (q == nullptr) {
            H = p->next;
        }
        else {
            q->next = p->next;
        }
        delete p;
    }
public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            HT[i] = nullptr;
        }
    }
    void Insert(Word* w) {
        int index = hash(w->text);
        SortedInsert(HT[index], w);
    }
    HNode* Searching(string key) {
        int index = hash(key);
        return Search(HT[index], key);
    }
    void Delete(string key) {
        int index = hash(key);
        DeleteNode(HT[index], key);
    }
    void Display() {
        for (int i = 0; i < 10; i++) {
            cout << "HT[" << i << "]: ";
            HNode* p = HT[i];
            while (p != nullptr) {
                cout << p->data->text << " -> ";
                p = p->next;
            }
            cout << "NULL" << endl;
        }
    }
    ~HashTable() {
        for (int i = 0; i < 10; i++) {
            HNode* p = HT[i];
            while (p != nullptr)
            {
                HNode* temp = p;
                p = p->next;
                delete temp;
            }
        }
    }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
};