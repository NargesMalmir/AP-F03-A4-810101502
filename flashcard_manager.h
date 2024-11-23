#ifndef FLASHCARD_MANAGER_H
#define FLASHCARD_MANAGER_H

#include "box.h"
#include "progress_tracker.h"
using namespace std;

void addFlashcard(int questionNum, Box& dailyBox);
void reviewFlashcards(Box& currentBox, Box& nextBox, int numToReview, 
                     ProgressTracker& progressTracker, Box& monthlyBox, 
                     Box& weeklyBox, Box& every3DayBox, Box& dailyBox, 
                     int currentDay);
void reviewToday(Box& monthlyBox, Box& weeklyBox, Box& every3DayBox, 
                Box& dailyBox, int numToReview, bool& reviewedToday,
                ProgressTracker& progressTracker, int currentDay);
void nextDay(int& currentDay, bool& reviewedToday, int& streak, 
            ProgressTracker& progressTracker, Box& monthlyBox, 
            Box& weeklyBox, Box& every3DayBox, Box& dailyBox);
void showStreak(ProgressTracker& progressTracker);
void getProgressReport(int currentDay, ProgressTracker& progressTracker, 
                      Box& monthlyBox);
void getReport(int startDay, int endDay, ProgressTracker& progressTracker);
void processCommand(const string& input, Box& dailyBox, Box& weeklyBox, 
                   Box& every3DayBox, Box& monthlyBox, ProgressTracker& progressTracker,
                   int& currentDay, int& streak, bool& reviewedToday);

#endif