#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

class Flashcard
{
private:
    string question;
    string answer;
    int incorrectAnswerCount;

public:
    Flashcard(const string &q, const string &a) : question(q), answer(a), incorrectAnswerCount(0) {}

    string getQuestion() const { return question; }
    string getAnswer() const { return answer; }

    void checkAnswer(const string &userAnswer)
    {
        if (userAnswer == answer)
        {
            cout << "Your answer was correct! Well done, keep it up!" << endl;
            incorrectAnswerCount = 0;
        }
        else
        {
            incorrectAnswerCount++;
            cout << "Your answer was incorrect. Don't worry! The correct answer is: "
                 << answer << "." << " Keep practicing!" << endl;
        }
    }

    int getIncorrectAnswerCount() const { return incorrectAnswerCount; }
    void resetIncorrectAnswerCount() { incorrectAnswerCount = 0; }
};

class ReviewDay
{
public:
    int day;
    int correctAnswers;
    int incorrectAnswers;

    ReviewDay(int d, int correct, int incorrect) : day(d), correctAnswers(correct), incorrectAnswers(incorrect) {}
};

class Box
{
private:
    string boxType;
    vector<Flashcard> flashcards;

public:
    Box(const string &type) : boxType(type) {}

    void addFlashcard(const Flashcard &flashcard)
    {
        flashcards.push_back(flashcard);
    }

    const vector<Flashcard> &getFlashcards() const
    {
        return flashcards;
    }

    string getBoxType() const
    {
        return boxType;
    }

    void clear() { flashcards.clear(); }

    void removeFlashcard(int index)
    {
        flashcards.erase(flashcards.begin() + index);
    }
};
class ProgressTracker
{
private:
    vector<ReviewDay> reviewHistory;
    int streak;
    int daysReviewed;

public:
    ProgressTracker() : streak(0), daysReviewed(0) {}

    void addReviewDay(int day, int correct, int incorrect)
    {
        reviewHistory.push_back(ReviewDay(day, correct, incorrect));
    }

    vector<ReviewDay> getReviewHistory() const
    {
        return reviewHistory;
    }

    void incrementStreak()
    {
        streak++;
    }

    void resetStreak()
    {
        streak = 0;
    }

    int getStreak() const
    {
        return streak;
    }

    void markDayReviewed(int day)
    {
        daysReviewed++;
        addReviewDay(day, 0, 0);
    }

    int getDaysReviewed() const
    {
        return daysReviewed;
    }
};

void addFlashcard(int questionNum, Box &dailyBox)
{
    for (int i = 0; i < questionNum; ++i)
    {
        string question, answer;
        getline(cin, question);
        getline(cin, answer);
        Flashcard flashcard(question, answer);
        dailyBox.addFlashcard(flashcard);
    }
    cout << "Flashcards added to the daily box" << endl;
}
void reviewFlashcards(Box &currentBox, Box &nextBox, int numToReview, ProgressTracker &progressTracker,
                      Box &monthlyBox, Box &weeklyBox, Box &every3DayBox, Box &dailyBox, int currentDay)
{
    vector<Flashcard> currentCards = currentBox.getFlashcards();
    currentBox.clear();

    int reviewedCount = 0;
    int correctCount = 0;
    int incorrectCount = 0;

    for (size_t i = 0; i < min(static_cast<size_t>(numToReview), currentCards.size()); ++i)
    {
        Flashcard currentCard = currentCards[i];

        string userAnswer;
        cout << "Flashcard: " << currentCard.getQuestion() << endl;
        cout << "Your Answer:\n";
        getline(cin, userAnswer);

        currentCard.checkAnswer(userAnswer);

        if (userAnswer == currentCard.getAnswer())
        {
            correctCount++;
            nextBox.addFlashcard(currentCard);
        }
        else
        {
            incorrectCount++;
            if (currentBox.getBoxType() == "Daily" && currentCard.getIncorrectAnswerCount() > 2)
            {
                // For Daily box, reset the card and keep it in the Daily box
                currentCard.resetIncorrectAnswerCount();
                dailyBox.addFlashcard(currentCard);
            }
            else if (currentCard.getIncorrectAnswerCount() == 1)
            {
                currentBox.addFlashcard(currentCard);
            }
            else if (currentCard.getIncorrectAnswerCount() == 2)
            {
                if (currentBox.getBoxType() == "Monthly")
                {
                    weeklyBox.addFlashcard(currentCard);
                }
                else if (currentBox.getBoxType() == "Weekly")
                {
                    every3DayBox.addFlashcard(currentCard);
                }
                else if (currentBox.getBoxType() == "Every 3 Days")
                {
                    dailyBox.addFlashcard(currentCard);
                }
                else
                {
                    currentBox.addFlashcard(currentCard);
                }
            }
        }
        reviewedCount++;
    }

    for (size_t i = reviewedCount; i < currentCards.size(); ++i)
    {
        currentBox.addFlashcard(currentCards[i]);
    }

    if (reviewedCount > 0)
    {
        progressTracker.addReviewDay(currentDay, correctCount, incorrectCount);
    }
}

void reviewToday(Box &monthlyBox, Box &weeklyBox, Box &every3DayBox, Box &dailyBox, int numToReview, bool &reviewedToday,
                  ProgressTracker &progressTracker, int currentDay)
{
    int numReviewed = 0;
    if (currentDay % 30 == 0 && numReviewed < numToReview)
    {
        int monthlyReviewed = min(numToReview - numReviewed, (int)monthlyBox.getFlashcards().size());
        if (monthlyReviewed > 0)
        {
            reviewFlashcards(monthlyBox, monthlyBox, monthlyReviewed, progressTracker,
                             monthlyBox, weeklyBox, every3DayBox, dailyBox, currentDay);
            numReviewed += monthlyReviewed;
        }
    }

    if (currentDay % 7 == 0 && numReviewed < numToReview)
    {
        int weeklyReviewed = min(numToReview - numReviewed, (int)weeklyBox.getFlashcards().size());
        if (weeklyReviewed > 0)
        {
            reviewFlashcards(weeklyBox, monthlyBox, weeklyReviewed, progressTracker,
                             monthlyBox, weeklyBox, every3DayBox, dailyBox, currentDay);
            numReviewed += weeklyReviewed;
        }
    }

    if (currentDay % 3 == 0 && numReviewed < numToReview)
    {
        int every3DayReviewed = min(numToReview - numReviewed, (int)every3DayBox.getFlashcards().size());
        if (every3DayReviewed > 0)
        {
            reviewFlashcards(every3DayBox, weeklyBox, every3DayReviewed, progressTracker,
                             monthlyBox, weeklyBox, every3DayBox, dailyBox, currentDay);
            numReviewed += every3DayReviewed;
        }
    }

    if (numReviewed < numToReview)
    {
        int dailyReviewed = min(numToReview - numReviewed, (int)dailyBox.getFlashcards().size());
        if (dailyReviewed > 0)
        {
            reviewFlashcards(dailyBox, every3DayBox, dailyReviewed, progressTracker,
                             monthlyBox, weeklyBox, every3DayBox, dailyBox, currentDay);
            numReviewed += dailyReviewed;
        }
    }

    reviewedToday = numReviewed > 0;
    if (reviewedToday)
    {
        progressTracker.markDayReviewed(currentDay);
    }

    cout << "You've completed today's review! Keep the momentum going and continue building your knowledge, one flashcard at a time!" << endl;
}

void demoteCard(Box &sourceBox, Box &targetBox, const string &sourceType, const string &targetType)
{
    vector<Flashcard> cards = sourceBox.getFlashcards();
    sourceBox.clear();

    for (const Flashcard &card : cards)
    {
        targetBox.addFlashcard(card);
    }
}

void checkMissedReviewd(int currentDay, Box &monthlyBox, Box &weeklyBox,
                          Box &every3DayBox, Box &dailyBox, bool reviewedToday)
{
    if (!reviewedToday)
    {

        if (currentDay % 30 == 0)
        {
            demoteCard(monthlyBox, weeklyBox, "Monthly", "Weekly");
        }
        if (currentDay % 7 == 0)
        {
            demoteCard(weeklyBox, every3DayBox, "Weekly", "Every 3 Days");
        }
        if (currentDay % 3 == 0)
        {
            demoteCard(every3DayBox, dailyBox, "Every 3 Days", "Daily");
        }
    }
}

void next_day(int &currentDay, bool &reviewedToday, int &streak, ProgressTracker &progressTracker,
              Box &monthlyBox, Box &weeklyBox, Box &every3DayBox, Box &dailyBox)
{
    checkMissedReviewd(currentDay, monthlyBox, weeklyBox, every3DayBox, dailyBox, reviewedToday);

    if (!reviewedToday)
    {
        progressTracker.resetStreak();
    }
    else
    {
        progressTracker.incrementStreak();
    }

    reviewedToday = false;
    currentDay++;

    cout << "Good morning! Today is day " << currentDay << " of our journey." << endl;
    cout << "Your current streak is: " << progressTracker.getStreak() << endl;
    cout << "Start reviewing to keep your streak!" << endl;
}

void showStreak(ProgressTracker &progressTracker)
{
    cout << "Your current streak is: " << progressTracker.getStreak() << "\nkeep going!" << endl;
}

void getProgressReport(int currentDay, ProgressTracker &progressTracker, Box &monthlyBox)
{
    cout << "Challenge Progress Report" << endl;
    cout << "\n";
    cout << "Day of the Challenge: " << currentDay << endl;
    cout << "Streak: " << progressTracker.getStreak() << endl;
    cout << "Total Days Participated: " << progressTracker.getDaysReviewed() << endl;
    cout << "Mastered Flashcards: " << monthlyBox.getFlashcards().size() << endl;
    cout << "\n";
    cout << "Keep up the great work! You're making steady progress toward mastering your flashcards." << endl;
}

void getReport(int startDay, int endDay, ProgressTracker &progressTracker)
{
    vector<ReviewDay> reviewHistory = progressTracker.getReviewHistory();
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int totalReviewed = 0;

    for (const ReviewDay &review : reviewHistory)
    {
        if (review.day >= startDay && review.day <= endDay)
        {
            totalCorrect += review.correctAnswers;
            totalIncorrect += review.incorrectAnswers;
            totalReviewed += review.correctAnswers + review.incorrectAnswers; // Total reviewed cards
        }
    }

    if (startDay == endDay)
    {
        cout << "Day: " << startDay << "\n";
    }
    else
    {
        cout << "Day: " << startDay << " to " << endDay << "\n";
    }

    cout << "Correct Answers: " << totalCorrect << endl;
    cout << "Incorrect Answers: " << totalIncorrect << endl;
    cout << "Total Reviewed: " << totalReviewed << endl;
}

int main()
{
    Box dailyBox("Daily");
    Box weeklyBox("Weekly");
    Box every3DayBox("Every 3 Days");
    Box monthlyBox("Monthly");
    ProgressTracker progressTracker;
    int currentDay = 1;
    int streak = 0;
    bool reviewedToday = false;
    string input;

    while (getline(cin, input))
    {
        stringstream ss(input);
        string commandWord;
        ss >> commandWord;

        if (commandWord == "add_flashcard")
        {
            int questionNum;
            ss >> questionNum;
            addFlashcard(questionNum, dailyBox);
        }
        else if (commandWord == "review_today")
        {
            int numToReview;
            ss >> numToReview;
            reviewToday(monthlyBox, weeklyBox, every3DayBox, dailyBox, numToReview,
                         reviewedToday, progressTracker, currentDay);
        }
        else if (commandWord == "next_day")
        {
            next_day(currentDay, reviewedToday, streak, progressTracker,
                     monthlyBox, weeklyBox, every3DayBox, dailyBox); // Fixed function call
        }
        else if (commandWord == "streak")
        {
            showStreak(progressTracker);
        }
        else if (commandWord == "get_report")
        {
            int startDay, endDay;
            ss >> startDay >> endDay;
            getReport(startDay, endDay, progressTracker);
        }
        else if (commandWord == "get_progressreport")
        {
            getProgressReport(currentDay, progressTracker, monthlyBox);
        }
        else if (commandWord == "exit")
        {
            break;
        }
    }
    return 0;
};
