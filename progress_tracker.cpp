#include "progress_tracker.h"
using namespace std;

ProgressTracker::ProgressTracker() : streak(0), daysReviewed(0) {}

void ProgressTracker::addReviewDay(int day, int correct, int incorrect) {
    reviewHistory.push_back(ReviewDay(day, correct, incorrect));
}

vector<ReviewDay> ProgressTracker::getReviewHistory() const {
    return reviewHistory;
}

void ProgressTracker::incrementStreak() {
    streak++;
}

void ProgressTracker::resetStreak() {
    streak = 0;
}

int ProgressTracker::getStreak() const {
    return streak;
}

void ProgressTracker::markDayReviewed(int day) {
    daysReviewed++;
    addReviewDay(day, 0, 0);
}

int ProgressTracker::getDaysReviewed() const {
    return daysReviewed;
}