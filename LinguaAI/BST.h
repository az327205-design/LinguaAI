#pragma once
#include <iostream>
#include <string>
#include "Word.h"
using namespace std;

class Node {
public:
    Node* lchild;
    Word* data;
    Node* rchild;
    Node(Word* value) {
        lchild = nullptr;
        data = value;
        rchild = nullptr;
    }
};
class BST {
private:
    Node* root;
public:
    BST() {
        root = nullptr;
    }
    Node* getRoot() {
        return root;
    }
    void iInsert(Word* key) {
        Node* t = root;
        Node* p;
        Node* r = nullptr;
        if (root == nullptr) {
            p = new Node(key);
            root = p;
            return;
        }
        while (t != nullptr) {
            r = t;
            if (key->text < t->data->text)
                t = t->lchild;
            else if (key->text > t->data->text)
                t = t->rchild;
            else
                return;
        }
        p = new Node(key);
        if (key->text < r->data->text)
            r->lchild = p;
        else
            r->rchild = p;
    }
    Node* iSearch(string key) {
        Node* t = root;
        while (t != nullptr) {
            if (key == t->data->text)
                return t;
            else if (key < t->data->text)
                t = t->lchild;
            else
                t = t->rchild;
        }
        return nullptr;
    }
    void Inorder(Node* p, Word* A[], int& n) {
        if (p) {
            Inorder(p->lchild, A, n);
            A[n] = p->data;
            n++;
            Inorder(p->rchild, A, n);
        }
    }
    void Preorder(Node* p, Word* A[], int& n) {
        if (p) {
            A[n] = p->data;
            n++;
            Preorder(p->lchild, A, n);
            Preorder(p->rchild, A, n);
        }
    }
    Node* rInsert(Node* p, Word* key) {
        if (p == nullptr)
            return new Node(key);
        if (key->text < p->data->text)
            p->lchild = rInsert(p->lchild, key);
        else if (key->text > p->data->text)
            p->rchild = rInsert(p->rchild, key);
        return p;
    }
    void rInsert(Word* key) {
        root = rInsert(root, key);
    }
    Node* rSearch(Node* p, string key) {
        if (p == nullptr)
            return nullptr;
        if (key == p->data->text)
            return p;
        else if (key < p->data->text)
            return rSearch(p->lchild, key);
        else
            return rSearch(p->rchild, key);
    }
    Node* Delete(Node* p, string key) {
        Node* q;
        if (p == nullptr)
            return nullptr;
        if (key < p->data->text)
            p->lchild = Delete(p->lchild, key);
        else if (key > p->data->text)
            p->rchild = Delete(p->rchild, key);
        else {
            if (p->lchild == nullptr && p->rchild == nullptr) {
                delete p;
                return nullptr;
            }
            if (Height(p->lchild) > Height(p->rchild)) {
                q = InPre(p->lchild);
                p->data = q->data;
                p->lchild = Delete(p->lchild, q->data->text);
            }
            else { 
                q = InSucc(p->rchild);
                p->data = q->data;
                p->rchild = Delete(p->rchild, q->data->text);
            }
        }
        return p;
    }
    void Delete(string key) {
        root = Delete(root, key);
    }
    int Height(Node* p) {
        int x, y;
        if (p == nullptr)
            return 0;
        x = Height(p->lchild);
        y = Height(p->rchild);
        return (x > y) ? x + 1 : y + 1;
    }
    Node* InPre(Node* p) {
        while (p != nullptr && p->rchild != nullptr)
            p = p->rchild;
        return p;
    }
    Node* InSucc(Node* p) {
        while (p != nullptr && p->lchild != nullptr)
            p = p->lchild;
        return p;
    }
};
