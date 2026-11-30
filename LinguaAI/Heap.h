#pragma once
#include <iostream>
#include "Word.h"
using namespace std;

void Insert(Word* A[], int& n, Word* key) {
    n++;
    int i = n;
    A[i] = key;
    while (i > 1 && A[i]->score > A[i / 2]->score) {
        Word* temp = A[i];
        A[i] = A[i / 2];
        A[i / 2] = temp;
        i = i / 2;
    }
}
Word* Delete(Word* A[], int& n) {
    Word* val = A[1];
    A[1] = A[n];
    n--;
    int i = 1;
    while (2 * i <= n) {
        int j = 2 * i;
        if (j < n && A[j + 1]->score > A[j]->score) {
            j++;
        }
        if (A[i]->score < A[j]->score) {
            Word* temp = A[i];
            A[i] = A[j];
            A[j] = temp;
            i = j;
        }
        else {
            break;
        }
    }
    return val;
}
Word* FindMax(Word* A[], int n) {
    if (n < 1) {
        cout << "Heap is empty!" << endl;
        return nullptr;
    }
    return A[1];
}
void Heapify(Word* A[], int n) {
    for (int i = n / 2; i >= 1; i--) {
        int j = i;
        while (2 * j <= n) {
            int k = 2 * j;
            if (k < n && A[k + 1]->score > A[k]->score) {
                k++;
            }
            if (A[j]->score < A[k]->score) {
                Word* temp = A[j];
                A[j] = A[k];
                A[k] = temp;
                j = k;
            }
            else {
                break;
            }
        }
    }
}