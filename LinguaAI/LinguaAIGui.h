#pragma once
// GUI/web-friendly layer on top of LinguaAI.
// every function returns text or values that the web server sends to the browser.
#include <string>
#include <sstream>
#include <vector>
#include "LinguaAI.h"
using namespace std;

inline string trimText(string s) {
    size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
    return s.substr(a, b - a);
}

struct WordRow {
    string text;
    string meaning;
    int difficulty;
    int level;
    int correct;
    int wrong;
    int due;
};

struct Summary {
    int day, words, mastered, due, height, correct, wrong;
};

class LinguaAIGui : public LinguaAI {
private:
    // quiz session (Queue of questions)
    Queue* quizQ;
    Word* quizCur;
    int quizAsked, quizRight, quizCount;
    // revision session (Queue of due words)
    Queue* revQ;
    Word* revCur;
    int revDue, revDone;
    // flashcard session (Circular Linked List)
    CircularLinkedList* deck;
    CNode* card;
    int cardNo, cardTotal;

    struct Totals { int correct, wrong, mastered, due; };
    Totals totals() {
        Totals t = { 0, 0, 0, 0 };
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            t.correct += A[i]->correct;
            t.wrong += A[i]->wrong;
            if (A[i]->level >= 4) t.mastered++;
            if (A[i]->nextReviewDay <= today) t.due++;
        }
        delete[] A;
        return t;
    }

public:
    LinguaAIGui() {
        quizQ = nullptr; quizCur = nullptr; quizAsked = quizRight = quizCount = 0;
        revQ = nullptr; revCur = nullptr; revDue = revDone = 0;
        deck = nullptr; card = nullptr; cardNo = cardTotal = 0;
    }
    ~LinguaAIGui() { endSession(); }

    // Throws away any running quiz / revision / flashcard session.
    void endSession() {
        delete quizQ;  quizQ = nullptr;  quizCur = nullptr;
        delete revQ;   revQ = nullptr;   revCur = nullptr;
        delete deck;   deck = nullptr;   card = nullptr;
    }

    // ---------- dictionary ----------
    bool addNew(string text, string meaning, int difficulty) {
        return addWord(trimText(text), trimText(meaning), difficulty);
    }
    bool removeExisting(string text) {
        bool ok = removeWord(trimText(text));
        if (ok) endSession();      // the removed word may be inside a queue / deck
        return ok;
    }
    // All words in alphabetical order (BST inorder), optionally only those starting with prefix.
    vector<WordRow> rows(string prefix) {
        prefix = toLower(trimText(prefix));
        vector<WordRow> out;
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) {
            Word* w = A[i];
            if (w->text.compare(0, prefix.size(), prefix) == 0) {
                WordRow r;
                r.text = w->text;
                r.meaning = w->meaning;
                r.difficulty = w->difficulty;
                r.level = w->level;
                r.correct = w->correct;
                r.wrong = w->wrong;
                r.due = w->nextReviewDay;
                out.push_back(r);
            }
        }
        delete[] A;
        return out;
    }
    int treeHeight() { return dictionary.Height(dictionary.getRoot()); }

    // ---------- quiz ----------
    bool quizStart() {
        endSession();
        if (total == 0) return false;
        int hn;
        Word** H = buildHeap(hn);                 // Heap: highest priority first
        quizQ = new Queue(6);                     // Queue: up to 5 questions
        quizCount = 0;
        while (quizCount < 5 && hn > 0) {
            quizQ->enqueue(Delete(H, hn));
            quizCount++;
        }
        delete[] H;
        quizAsked = 0;
        quizRight = 0;
        quizCur = quizQ->dequeue();
        return true;
    }
    bool quizActive() { return quizCur != nullptr; }
    string quizQuestion() {
        ostringstream o;
        o << "Question " << (quizAsked + 1) << " of " << quizCount << "\n"
            << "What is the word for \"" << quizCur->meaning << "\"?\n"
            << "(" << quizCur->text.length() << " letters, starts with " << quizCur->text[0] << ")";
        return o.str();
    }
    // Returns the feedback line; afterwards quizActive() says whether another question is waiting.
    string quizSubmit(string answer) {
        bool ok = (toLower(trimText(answer)) == quizCur->text);
        applyAnswer(quizCur, ok);
        quizAsked++;
        string fb;
        if (ok) { quizRight++; fb = "Correct!"; }
        else fb = "Wrong. The answer is: " + quizCur->text;
        quizCur = quizQ->isEmpty() ? nullptr : quizQ->dequeue();
        return fb;
    }
    string quizSummary() {
        ostringstream o;
        o << "Quiz finished: " << quizRight << " out of " << quizAsked << " correct.";
        return o.str();
    }

    // ---------- revision ----------
    int revStart() {                               // returns how many words are due
        endSession();
        revQ = new Queue(total + 1);
        revDue = scheduleRevision(*revQ);          // Heap order -> Queue
        revDone = 0;
        if (revDue == 0) { delete revQ; revQ = nullptr; return 0; }
        revCur = revQ->dequeue();
        return revDue;
    }
    bool revActive() { return revCur != nullptr; }
    string revIndex() {
        ostringstream o;
        o << (revDone + 1) << " of " << revDue;
        return o.str();
    }
    string revWord() { return revCur->text; }
    string revMeaning() { return revCur->meaning; }
    void revAnswer(bool remembered) {
        applyAnswer(revCur, remembered);
        revDone++;
        revCur = revQ->isEmpty() ? nullptr : revQ->dequeue();
    }

    // ---------- flashcards ----------
    bool deckStart() {
        endSession();
        if (total == 0) return false;
        deck = new CircularLinkedList;
        int n;
        Word** A = allWords(n);
        for (int i = 0; i < n; i++) deck->insert(A[i]);
        delete[] A;
        card = deck->getHead();
        cardNo = 1;
        cardTotal = n;
        return true;
    }
    bool deckActive() { return card != nullptr; }
    string cardIndex() {
        ostringstream o;
        o << cardNo << " of " << cardTotal;
        return o.str();
    }
    string cardWord() { return card->data->text; }
    string cardMeaning() { return card->data->meaning; }
    // Moves to the next card. Returns true when the circular list wrapped back to the first card.
    bool cardNext() {
        card = card->next;
        if (card == deck->getHead()) { cardNo = 1; return true; }
        cardNo++;
        return false;
    }

    // ---------- tools ----------
    string recommendText(int k) {
        if (total == 0) return "No words yet.";
        ostringstream o;
        int hn;
        Word** H = buildHeap(hn);
        o << "Recommended practice (most needed first):\n";
        for (int i = 1; i <= k && hn > 0; i++) {
            Word* w = Delete(H, hn);
            o << i << ". " << w->text << " (score " << w->score << ") - ";
            if (w->attempts() == 0) o << "not practised yet";
            else if (w->wrong > w->correct) o << "many mistakes (" << w->wrong << " wrong)";
            else if (w->nextReviewDay < today) o << "overdue for revision";
            else o << "keep practising (level " << w->level << ")";
            o << "\n";
        }
        delete[] H;
        return o.str();
    }
    string statsText() {
        Totals t = totals();
        ostringstream o;
        o << "Day " << today << " | words: " << total << " | mastered: " << t.mastered
            << " | due today: " << t.due << "\n";
        o << "Answers: " << (t.correct + t.wrong) << " (correct " << t.correct << ", wrong " << t.wrong << ")";
        if (t.correct + t.wrong > 0) o << "  accuracy " << (t.correct * 100 / (t.correct + t.wrong)) << "%";
        o << "\n";
        return o.str();
    }
    Summary summary() {
        Totals t = totals();
        Summary s;
        s.day = today;
        s.words = total;
        s.mastered = t.mastered;
        s.due = t.due;
        s.height = treeHeight();
        s.correct = t.correct;
        s.wrong = t.wrong;
        return s;
    }
    string statusLine() {
        Totals t = totals();
        ostringstream o;
        o << "Day " << today << "   |   Words: " << total << "   |   Mastered: " << t.mastered
            << "   |   Due today: " << t.due << "   |   BST height: " << treeHeight() << "   |   Accuracy: ";
        if (t.correct + t.wrong > 0) o << (t.correct * 100 / (t.correct + t.wrong)) << "%";
        else o << "-";
        return o.str();
    }
    bool undo(string& message) {                   // Stack pop
        if (history.isEmpty()) { message = "Nothing to undo."; return false; }
        UndoRecord r = history.pop();
        r.word->correct = r.correct;
        r.word->wrong = r.wrong;
        r.word->level = r.level;
        r.word->nextReviewDay = r.nextReviewDay;
        message = "Undid the last answer for '" + r.word->text + "'.";
        return true;
    }
    void advanceDay() {
        endSession();
        today++;
    }
};

