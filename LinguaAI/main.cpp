#include <iostream>
#include <string>
#include "LinguaAI.h"
using namespace std;

void addSampleWords(LinguaAI& app) {
    app.addWord("hola", "hello", 1);
    app.addWord("casa", "house", 1);
    app.addWord("amigo", "friend", 1);
    app.addWord("agua", "water", 1);
    app.addWord("biblioteca", "library", 3);
    app.addWord("escuela", "school", 2);
    app.addWord("comer", "eat", 2);
    app.addWord("gato", "cat", 1);
    app.addWord("queso", "cheese", 2);
    app.addWord("manana", "tomorrow", 3);
    app.addWord("libro", "book", 1);
    app.addWord("perro", "dog", 1);
    app.addWord("ventana", "window", 3);
    app.addWord("trabajo", "work", 3);
    app.addWord("zapato", "shoe", 2);
}

int main() {
    LinguaAI app;
    addSampleWords(app);
    cout << "=== LinguaAI - Intelligent Language Learning Assistant ===" << endl;
    string choice;
    while (true) {
        cout << endl << "--- Day " << app.day() << " | " << app.wordCount() << " words ---" << endl;
        cout << " 1. Add word            7. Undo last answer" << endl;
        cout << " 2. Remove word         8. Revision session (due words)" << endl;
        cout << " 3. Search word         9. Flashcards" << endl;
        cout << " 4. List dictionary    10. Practice recommendations" << endl;
        cout << " 5. Search by prefix   11. Statistics" << endl;
        cout << " 6. Take a quiz        12. Go to next day" << endl;
        cout << " 0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;


        if (choice == "1") {
            string word, meaning, d;
            cout << "Word: ";
            cin >> word;
            cout << "Meaning (one word): ";
            cin >> meaning;
            cout << "Difficulty (1-5): ";
            cin >> d;
            int difficulty = 1;
            if (d[0] >= '1' && d[0] <= '5') {
                difficulty = d[0] - '0';
            }
            if (app.addWord(word, meaning, difficulty)) {
                cout << "Added." << endl;
            }
            else {
                cout << "That word already exists." << endl;
            }
        }
        else if (choice == "2") {
            string word;
            cout << "Word to remove: ";
            cin >> word;
            if (app.removeWord(word)) {
                cout << "Removed." << endl;
            }
            else {
                cout << "Word not found." << endl;
            }
        }
        else if (choice == "3") {
            string word;
            cout << "Word: ";
            cin >> word;
            app.searchWord(word);
        }
        else if (choice == "4") {
            app.listAll();
        }
        else if (choice == "5") {
            string prefix;
            cout << "Starts with: ";
            cin >> prefix;
            app.listPrefix(prefix);
        }
        else if (choice == "7") {
            if (!app.undoLastAnswer()) {
                cout << "Nothing to undo." << endl;
            }
        }
        else if (choice == "12") {
            app.nextDay();
        }
        else if (choice == "0") {
            cout << "Goodbye!" << endl;
            break;
        }
        else if (choice == "6") {
            app.quiz();
        }
        else if (choice == "8") {
            app.runRevision();
        }
        else if (choice == "9") {
            app.flashcards();
        }
        else if (choice == "10") {
            app.recommend(5);
        }
        else if (choice == "11") {
            app.stats();
        }
        else {
            cout << "Invalid choice, try again." << endl;
        }
    }
    return 0;
}

