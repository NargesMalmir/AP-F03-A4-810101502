#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class Box; // Forward declaration

class Flashcard
{
private:
    string question;
    string answer;
    int incorrectAns;
    string currentBox; // To track the current box

public:
    Flashcard(const string &q, const string &a) : question(q), answer(a), incorrectAns(0), currentBox("Daily") {}

    string getQuestion() const { return question; }
    string getAnswer() const { return answer; }
    int getIncorrectAns() const { return incorrectAns; }
    string getCurrentBox() const { return currentBox; }
    void setCurrentBox(const string &boxType) { currentBox = boxType; }
    void incIncorrectAns() { incorrectAns++; }
    bool checkAnswer(const string &userAnswer, Box &dailyBox, Box &every3DayBox, Box &weeklyBox, Box &monthlyBox);
};

class Box
{
private:
    string boxType;
    vector<Flashcard> flashcards;

public:
    Box(const string &type) : boxType(type) {}

    void addFlashcard(Flashcard &flashcard)
    {
        flashcards.push_back(flashcard);
        flashcard.setCurrentBox(boxType); // Update the flashcard's current box
    }

    void removeFlashcard(const Flashcard &flashcard)
    {
        for (auto it = flashcards.begin(); it != flashcards.end(); it++)
        {
            if (it->getQuestion() == flashcard.getQuestion() && it->getAnswer() == flashcard.getAnswer())
            {
                flashcards.erase(it);
                return;
            }
        }
    }

    vector<Flashcard> &getFlashcards()
    {
        return flashcards;
    }

    string getBoxType() const
    {
        return boxType;
    }

    // Function to handle moving flashcards after answering
    bool moveFlashcardToNextBox(Flashcard &flashcard, Box &nextBox)
    {
        if (boxType == "Daily" && flashcard.getCurrentBox() == "Daily")
        {
            removeFlashcard(flashcard);
            nextBox.addFlashcard(flashcard);
            return true;
        }
        else if (boxType == "Every 3 Days" && flashcard.getCurrentBox() == "Every 3 Days")
        {
            removeFlashcard(flashcard);
            nextBox.addFlashcard(flashcard);
            return true;
        }
        else if (boxType == "Weekly" && flashcard.getCurrentBox() == "Weekly")
        {
            removeFlashcard(flashcard);
            nextBox.addFlashcard(flashcard);
            return true;
        }
        else if (boxType == "Monthly" && flashcard.getCurrentBox() == "Monthly")
        {
            // No further movement from the Monthly box
            return false;
        }
        return false;
    }
};

bool Flashcard::checkAnswer(const string &userAnswer, Box &dailyBox, Box &every3DayBox, Box &weeklyBox, Box &monthlyBox)
{
    if (userAnswer == answer)
    {
        cout << "Your answer was correct! Well done, keep it up!" << endl;

        // Move the flashcard to the next box
        if (currentBox == "Daily")
        {
            cout << "Moving from Daily to Every 3 Days.\n";
            return dailyBox.moveFlashcardToNextBox(*this, every3DayBox);
        }
        else if (currentBox == "Every 3 Days")
        {
            cout << "Moving from Every 3 Days to Weekly.\n";
            return every3DayBox.moveFlashcardToNextBox(*this, weeklyBox);
        }
        else if (currentBox == "Weekly")
        {
            cout << "Moving from Weekly to Monthly.\n";
            return weeklyBox.moveFlashcardToNextBox(*this, monthlyBox);
        }
        else if (currentBox == "Monthly")
        {
            cout << "Already in the Monthly Box! Great job!\n";
        }
    }
    else
    {
        cout << "Your answer was incorrect. The correct answer is: " << answer << ".\n";
        incIncorrectAns();

        // After 2 incorrect answers, move the flashcard back to the previous box
        if (incorrectAns == 2)
        {
            if (currentBox == "Every 3 Days")
            {
                cout << "Moving back from Every 3 Days to Daily.\n";
                return every3DayBox.moveFlashcardToNextBox(*this, dailyBox);
            }
            else if (currentBox == "Weekly")
            {
                cout << "Moving back from Weekly to Every 3 Days.\n";
                return weeklyBox.moveFlashcardToNextBox(*this, every3DayBox);
            }
            else if (currentBox == "Monthly")
            {
                cout << "Moving back from Monthly to Weekly.\n";
                return monthlyBox.moveFlashcardToNextBox(*this, weeklyBox);
            }
        }
    }
    return false;
}

void addFlashcard(int questionNum, Box &dailyBox)
{
    for (int i = 0; i < questionNum; ++i)
    {
        string question, answer;
        cout << "Enter Question " << i + 1 << ": ";
        getline(cin, question);
        cout << "Enter Answer " << i + 1 << ": ";
        getline(cin, answer);
        Flashcard flashcard(question, answer);
        dailyBox.addFlashcard(flashcard); // Add to the daily box
    }
}

void reviewFlashcards(Box &monthlyBox, Box &weeklyBox, Box &every3DayBox, Box &dailyBox, int numToReview, int &streak, bool &hasReviewed)
{
    vector<Box *> boxes = {&dailyBox, &every3DayBox, &weeklyBox, &monthlyBox};
    int reviewedCount = 0;

    for (Box *box : boxes)
    {
        vector<Flashcard> flashcardsCopy = box->getFlashcards(); // Temporary copy
        for (Flashcard &flashcard : flashcardsCopy)
        {
            if (reviewedCount >= numToReview)
                return;

            cout << "Reviewing Flashcard in " << box->getBoxType() << ": " << flashcard.getQuestion() << endl;

            string userAnswer;
            cout << "Your Answer: ";
            getline(cin, userAnswer);

            flashcard.checkAnswer(userAnswer, dailyBox, every3DayBox, weeklyBox, monthlyBox);

            reviewedCount++;
        }
    }

    if (!hasReviewed)
    {
        hasReviewed = true;
        streak++;
        cout << "You've completed today's review!" << endl;
    }
}

void showStreak(int streak)
{
    cout << "Current streak: " << streak << " consecutive days of review!" << endl;
}

void nextDay(int &currentDay, int &streak, bool hasReviewed)
{
    if (!hasReviewed)
    {
        streak = 0;
    }
    currentDay++;
    cout << "Day " << currentDay << " has begun!" << endl;
}

int main()
{
    Box dailyBox("Daily");
    Box weeklyBox("Weekly");
    Box every3DayBox("Every 3 Days");
    Box monthlyBox("Monthly");
    string input;
    int currentDay = 1;
    int streak = 0;
    bool hasReviewed = false;

    while (true)
    {
        cout << "\nEnter command: ";
        getline(cin, input);
        stringstream ss(input);
        string commandWord;
        ss >> commandWord;

        if (commandWord == "add_flashcard")
        {
            int cardsNum;
            ss >> cardsNum;
            addFlashcard(cardsNum, dailyBox);
        }
        else if (commandWord == "review_today")
        {
            int numToReview;
            ss >> numToReview;
            reviewFlashcards(monthlyBox, weeklyBox, every3DayBox, dailyBox, numToReview, streak, hasReviewed);
        }
        else if (commandWord == "next_day")
        {
            nextDay(currentDay, streak, hasReviewed);
            hasReviewed = false;
        }
        else if (commandWord == "streak")
        {
            showStreak(streak);
        }
        else if (commandWord == "exit")
        {
            break;
        }
    }

    cout << "Flashcards added to the daily box" << endl;
    return 0;
}
