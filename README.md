# LinguaAI - Intelligent Language Learning Assistant

A Data Structures course project written in C++.

LinguaAI is a console program that helps a learner build vocabulary. It stores words, runs quizzes, tracks quiz performance, schedules revision, and recommends what to practise next based on the learner's mistakes and proficiency.

## Team

| Name | Roll No. |
|------|----------|
| Afra Jamshed | 25F-0045 |
| Abdullah Zafar | 25F-0028 |

## How to run (Visual Studio)

1. Clone the repository with **Git > Clone Repository**.
2. Open **LinguaAI.sln** in Visual Studio.
3. Press **Ctrl+F5** (Debug > Start Without Debugging) to build and run.

A console window opens with the menu. Type the number of an option and press Enter.

## Menu

| Option | What it does |
|--------|--------------|
| 1 | Add a word (word, meaning, difficulty 1 to 5) |
| 2 | Remove a word |
| 3 | Search for a word |
| 4 | List the whole dictionary in alphabetical order (also shows the BST height) |
| 5 | Search by prefix (all words starting with the letters you type) |
| 6 | Take a quiz of 5 questions |
| 7 | Undo the last quiz or revision answer |
| 8 | Revision session (words that are due today) |
| 9 | Flashcards |
| 10 | Practice recommendations (words that need practice the most) |
| 11 | Statistics |
| 12 | Go to the next day (moves the revision schedule forward) |
| 0 | Exit |

## Data structures used and where

| Data structure | File | Used for |
|----------------|------|----------|
| Hash Table (chaining) | `HashTable.h` | Fast word lookup when adding, searching and removing. An array of 10 linked lists with sorted insert. |
| Binary Search Tree | `BST.h` | Keeps the dictionary in alphabetical order. Used for listing, prefix search, and the tree height. |
| Stack | `Stack.h` | Undo history. Each answer is pushed, and undo pops the last one. |
| Heap (max-heap) | `Heap.h` | Ranks words by practice priority. The word that needs practice most comes out first (quiz, revision order, recommendations). |
| Queue (circular array) | `Queue.h` | Holds the quiz questions and the list of words due for revision. |
| Circular Linked List | `CircularLinkedList.h` | The flashcard deck. After the last card it goes back to the first. |

## Project files

| File | Purpose |
|------|---------|
| `Word.h` | The `Word` class (one vocabulary word) and `UndoRecord` (the saved state used by undo) |
| `Stack.h`, `Queue.h`, `Heap.h`, `CircularLinkedList.h`, `BST.h`, `HashTable.h` | The six data structures |
| `LinguaAI.h` | The program logic that joins the data structures together |
| `main.cpp` | The menu and the starting list of 15 sample words |

## How it works

- **Practice priority.** Each word gets a score from its mistake percentage, its difficulty, how many days it is overdue, and how low its level is. The heap always gives the word with the highest score first.
- **Quiz.** The 5 highest-priority words are taken out of the heap and placed in a queue. The learner is shown the meaning and types the word.
- **Revision schedule.** A word has a level from 0 to 4. A correct answer raises the level and sets the next revision day further away (after 1, 2, 4, 7 and then 14 days). A wrong answer sets the level back to 0 and the word is due again the next day. Words that are due are placed in a queue in priority order.
- **Undo.** Before each answer the word's old values are saved in an `UndoRecord` and pushed on the stack. Undo pops the last record and restores the word.
- **Sample words.** The program starts with 15 Spanish words. They are added in a balanced order so the BST stays short (height 4) instead of becoming a chain.

## Notes

- Words and meanings must be a single word with no spaces.
- Words are not case sensitive.
- Progress is not saved to a file. Every time the program starts it begins with the 15 sample words on day 1.
- The data structures are based on the code from our lab work. Only the data type was changed to store words. `Delete` was added to the hash table because the lab chaining code has none.
