#include "flashcard_manager.h"
#include <iostream>
using namespace std;

int main() {
    Box dailyBox("Daily");
    Box weeklyBox("Weekly");
    Box every3DayBox("Every 3 Days");
    Box monthlyBox("Monthly");
    ProgressTracker progressTracker;
    int currentDay = 1;
    int streak = 0;
    bool reviewedToday = false;
    string input;

    while (getline(cin, input)) {
        if (input == "exit") {
            break;
        }
        processCommand(input, dailyBox, weeklyBox, every3DayBox, monthlyBox,
                      progressTracker, currentDay, streak, reviewedToday);
                     
    }
    return 0;
}
