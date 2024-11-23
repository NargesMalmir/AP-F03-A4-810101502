#include "box.h"
using namespace std;

Box::Box(const string& type) : boxType(type) {}

void Box::addFlashcard(const Flashcard& flashcard) {
    flashcards.push_back(flashcard);
}

const vector<Flashcard>& Box::getFlashcards() const {
    return flashcards;
}

string Box::getBoxType() const {
    return boxType;
}

void Box::clear() {
    flashcards.clear();
}

void Box::removeFlashcard(int index) {
    flashcards.erase(flashcards.begin() + index);
}