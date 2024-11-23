#ifndef PROGRESS_TRACKER_H
#define PROGRESS_TRACKER_H

#include <vector>
#include "review_day.h"
using namespace std;

class ProgressTracker {
private:
    vector<ReviewDay> reviewHistory;
    int streak;
    int daysReviewed;

public:
    ProgressTracker();
    void addReviewDay(int day, int correct, int incorrect);
    vector<ReviewDay> getReviewHistory() const;
    void incrementStreak();
    void resetStreak();
    int getStreak() const;
    void markDayReviewed(int day);
    int getDaysReviewed() const;
};

#endif
