#pragma once
#include <iostream>
#include <string>
#include "Word.h"
#include "Stack.h"
#include "Queue.h"
#include "CircularLinkedList.h"
#include "Heap.h"
#include "HashTable.h"
#include "BST.h"
using namespace std;

class LinguaAI {
private:
    HashTable table;
    BST dictionary;
    Stack history;
    int today;
    int total;
    string toLower(string s) {
        for (int i = 0; i < s.length(); i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') {
                s[i] = s[i] + 32;
            }
        }
        return s;
    }
    int interval(int level) {
        if (level == 0) return 1;
        if (level == 1) return 2;
        if (level == 2) return 4;
        if (level == 3) return 7;
        return 14;
    }
    Word** allWords(int& n) {
        Word** A = new Word * [total + 1];
        n = 0;
        dictionary.Inorder(dictionary.getRoot(), A, n);
        return A;
    }


    void applyAnswer(Word* w, bool correct) {
        UndoRecord r;
        r.word = w;
        r.correct = w->correct;
        r.wrong = w->wrong;
        r.level = w->level;
        r.nextReviewDay = w->nextReviewDay;
        r.wasCorrect = correct;
        history.push(r);
        if (correct) {
            w->correct++;
            if (w->level < 4) {
                w->level++;
            }
            w->nextReviewDay = today + interval(w->level);
        }
        else {
            w->wrong++;
            w->level = 0;
            w->nextReviewDay = today + 1;
        }
    }
    void printWord(Word* w) {
        cout << w->text << "\t" << w->meaning << "\tdifficulty:" << w->difficulty << " level:" << w->level << " correct:" << w->correct << " wrong:" << w->wrong << " due on day " << w->nextReviewDay << endl;
    }
public:
    LinguaAI() {
        today = 1;
        total = 0;
    }
    ~LinguaAI() {
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            delete A[i];
        }
        delete[] A;
    }
    int day() { return today; }
    int wordCount() { return total; }


    bool addWord(string text, string meaning, int difficulty) {
        string key = toLower(text);
        if (table.Searching(key) != nullptr) {
            return false;
        }
        Word* w = new Word;
        w->text = key;
        w->meaning = meaning;
        w->difficulty = difficulty;
        w->nextReviewDay = today;
        table.Insert(w);
        dictionary.iInsert(w);
        total++;
        return true;
    }
    bool removeWord(string text) {
        string key = toLower(text);
        HNode* found = table.Searching(key);
        if (found == nullptr) {
            return false;
        }
        Word* w = found->data;
        table.Delete(key);
        dictionary.Delete(key);
        total--;
        while (!history.isEmpty()) {
            history.pop();
        }
        delete w;
        return true;
    }
    void searchWord(string text) {
        HNode* found = table.Searching(toLower(text));
        if (found == nullptr) {
            cout << "Word not found." << endl;
        }
        else {
            printWord(found->data);
        }
    }
    void listAll() {
        if (total == 0) {
            cout << "Dictionary is empty." << endl;
            return;
        }
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            printWord(A[i]);
        }
        delete[] A;
        cout << total << " words (BST height " << dictionary.Height(dictionary.getRoot()) << ")" << endl;
    }
    void listPrefix(string prefix) {
        prefix = toLower(prefix);
        int n;
        int found = 0;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            bool match = true;
            for (int j = 0; j < prefix.length(); j++) {
                if (j >= A[i]->text.length() || A[i]->text[j] != prefix[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                printWord(A[i]);
                found++;
            }
        }
        delete[] A;
        if (found == 0) {
            cout << "No words start with that prefix." << endl;
        }
    }
    

    bool undoLastAnswer() {
        if (history.isEmpty()) {
            return false;
        }
        UndoRecord r = history.pop();
        r.word->correct = r.correct;
        r.word->wrong = r.wrong;
        r.word->level = r.level;
        r.word->nextReviewDay = r.nextReviewDay;
        cout << "Undid the last answer for '" << r.word->text << "'." << endl;
        return true;
    }


    void nextDay() {
        today++;
        cout << "It is now day " << today << "." << endl;
    }
};
