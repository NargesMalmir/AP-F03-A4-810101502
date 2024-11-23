#ifndef BOX_H
#define BOX_H

#include <vector>
#include <string>
#include "flashcard.h"
using namespace std;

class Box {
private:
    string boxType;
    vector<Flashcard> flashcards;

public:
    Box(const string& type);
    void addFlashcard(const Flashcard& flashcard);
    const vector<Flashcard>& getFlashcards() const;
    string getBoxType() const;
    void clear();
    void removeFlashcard(int index);
};

#endif