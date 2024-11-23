#include "flashcard.h"
#include <iostream>
using namespace std;

Flashcard::Flashcard(const string& q, const string& a) 
    : question(q), answer(a), incorrectAnswerCount(0) {}

string Flashcard::getQuestion() const { return question; }
string Flashcard::getAnswer() const { return answer; }

void Flashcard::checkAnswer(const string& userAnswer) {
    if (userAnswer == answer) {
        cout << "Your answer was correct! Well done, keep it up!" << endl;
        incorrectAnswerCount = 0;
    } else {
        incorrectAnswerCount++;
        cout << "Your answer was incorrect. Don't worry! The correct answer is: "
             << answer << "." << " Keep practicing!" << endl;
    }
}

int Flashcard::getIncorrectAnswerCount() const { return incorrectAnswerCount; }
void Flashcard::resetIncorrectAnswerCount() { incorrectAnswerCount = 0; }
