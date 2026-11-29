#pragma once
#include <string>
using namespace std;
// One vocabulary word. Every data structure in the project stores pointers to these.

class Word {
public:
    string text; 
    string meaning;
    int difficulty;
    int correct;
    int wrong;
    int level;
    int nextReviewDay;
    int score;
    Word() {
        difficulty = 1;
        correct = 0;
        wrong = 0;
        level = 0;
        nextReviewDay = 1;
        score = 0;
    }
    int attempts() {
        return correct + wrong;
    }

    int priority(int today) {
        int mistakePercent;
        if (attempts() == 0) {
            mistakePercent = 50;
        }
        else {
            mistakePercent = wrong * 100 / attempts();
        }

        int overdue = 0;
        if (today > nextReviewDay) {
            overdue = today - nextReviewDay;
        }

        return mistakePercent / 2 + difficulty * 4 + overdue * 2 + (4 - level) * 3;
    }
};

// Old values of a word before an answer, so the answer can be undone (stored in the Stack).
class UndoRecord {
public:
    Word* word;
    int correct;
    int wrong;
    int level;
    int nextReviewDay;
    bool wasCorrect;
    UndoRecord() {
        word = nullptr;
        correct = 0;
        wrong = 0;
        level = 0;
        nextReviewDay = 1;
        wasCorrect = false;
    }
};
