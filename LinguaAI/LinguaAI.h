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

    Word** buildHeap(int& hn) {
        int n;
        Word** A = allWords(n);
        Word** H = new Word * [n + 1];
        hn = 0;
        for (int i = 0; i < n; i++) {
            A[i]->score = A[i]->priority(today);
            Insert(H, hn, A[i]);
        }
        delete[] A;
        return H;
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

    void quiz() {
        if (total == 0) {
            cout << "Add some words first." << endl;
            return;
        }

        int count = 5;                         
        int hn;
        Word** H = buildHeap(hn);
        Queue questions(count + 1);            
        for (int i = 0; i < count && hn > 0; i++) {
            questions.enqueue(Delete(H, hn));  
        }
        delete[] H;

        int right = 0;
        int asked = 0;
        while (!questions.isEmpty()) {
            Word* w = questions.dequeue();
            cout << endl << (asked + 1) << ") What is the word for \"" << w->meaning << "\"? ("
                << w->text.length() << " letters, starts with " << w->text[0] << ")" << endl;
            cout << "> ";
            string answer;
            cin >> answer;

            bool ok = (toLower(answer) == w->text);
            applyAnswer(w, ok);
            asked++;
            if (ok) {
                right++;
                cout << "Correct!" << endl;
            }
            else {
                cout << "Wrong. The answer is: " << w->text << endl;
            }
        }
        cout << endl << "Quiz finished: " << right << " out of " << asked << " correct." << endl;
    }

    int scheduleRevision(Queue& revisionQueue) {
        int hn;
        int due = 0;
        Word** H = buildHeap(hn);
        while (hn > 0) {
            Word* w = Delete(H, hn);
            if (w->nextReviewDay <= today) {
                revisionQueue.enqueue(w);
                due++;
            }
        }
        delete[] H;
        return due;
    }

    void runRevision() {
        Queue revisionQueue(total + 1);
        int due = scheduleRevision(revisionQueue);
        if (due == 0) {
            cout << "Nothing is due for revision today (day " << today << ")." << endl;
            return;
        }

        cout << due << " word(s) due for revision." << endl;
        while (!revisionQueue.isEmpty()) {
            Word* w = revisionQueue.dequeue();
            string input;
            cout << endl << "Word: " << w->text << endl;
            cout << "Type any letter + Enter to see the meaning: ";
            cin >> input;
            cout << "Meaning: " << w->meaning << endl;
            cout << "Did you remember it? (y/n): ";
            cin >> input;
            applyAnswer(w, input == "y" || input == "Y");
        }
        cout << endl << "Revision finished." << endl;
    }

    void flashcards() {
        if (total == 0) {
            cout << "Deck is empty." << endl;
            return;
        }
        CircularLinkedList deck;
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            deck.insert(A[i]);
        }
        delete[] A;
        deck.flashcards();
    }

    void recommend(int k) {
        if (total == 0) {
            cout << "No words yet." << endl;
            return;
        }
        int hn;
        Word** H = buildHeap(hn);
        cout << "Recommended practice (most needed first):" << endl;
        for (int i = 1; i <= k && hn > 0; i++) {
            Word* w = Delete(H, hn);
            cout << i << ". " << w->text << " (score " << w->score << ") - ";
            if (w->attempts() == 0) {
                cout << "not practised yet";
            }
            else if (w->wrong > w->correct) {
                cout << "many mistakes (" << w->wrong << " wrong)";
            }
            else if (w->nextReviewDay < today) {
                cout << "overdue for revision";
            }
            else {
                cout << "keep practising (level " << w->level << ")";
            }
            cout << endl;
        }
        delete[] H;
    }

    void stats() {
        int c = 0;
        int wr = 0;
        int mastered = 0;
        int due = 0;
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            c = c + A[i]->correct;
            wr = wr + A[i]->wrong;
            if (A[i]->level >= 4) {
                mastered++;
            }
            if (A[i]->nextReviewDay <= today) {
                due++;
            }
        }
        delete[] A;

        cout << "Day " << today << " | words: " << total << " | mastered: " << mastered
            << " | due today: " << due << endl;
        cout << "Answers: " << (c + wr) << " (correct " << c << ", wrong " << wr << ")";
        if (c + wr > 0) {
            cout << "  accuracy " << (c * 100 / (c + wr)) << "%";
        }
        cout << endl;
    }

};