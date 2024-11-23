#ifndef FLASHCARD_H
#define FLASHCARD_H

#include <string>
using namespace std;

class Flashcard {
private:
    string question;
    string answer;
    int incorrectAnswerCount;

public:
    Flashcard(const string& q, const string& a);
    string getQuestion() const;
    string getAnswer() const;
    void checkAnswer(const string& userAnswer);
    int getIncorrectAnswerCount() const;
    void resetIncorrectAnswerCount();
};

#endif