#include <stdio.h>

// Function declarations
void getUserGoal(float *goal);
void getStudyHours(float hours[], float goal);
void calculateStats(float hours[], float goal, float *total, int *daysMet);
void displayReport(float hours[], float goal, float total, int daysMet);
void printLine(int length);

// Main function
int main() {
    float dailyGoal;
    float hoursStudied[7];  // Array to store 7 days of study hours
    float totalHours = 0;
    int goalMetDays = 0;
    
    printLine(50);
    printf("    STUDY GOAL TRACKER v1.0\n");
    printLine(50);
    printf("\n");
    
    // Step 1: Get user's daily goal
    getUserGoal(&dailyGoal);
    
    // Step 2: Get study hours for each day
    getStudyHours(hoursStudied, dailyGoal);
    
    // Step 3: Calculate statistics
    calculateStats(hoursStudied, dailyGoal, &totalHours, &goalMetDays);
    
    // Step 4: Display weekly report
    displayReport(hoursStudied, dailyGoal, totalHours, goalMetDays);
    
    printf("\n");
    printLine(50);
    printf("Thank you for tracking your study goals!\n");
    printLine(50);
    
    return 0;
}

// Function to get user's daily goal
void getUserGoal(float *goal) {
    printf("Enter your daily study goal (hours): ");
    
    // Input validation - reject zero or negative values
    while (scanf("%f", goal) != 1 || *goal <= 0) {
        printf("Invalid input! Please enter a positive number: ");
        // Clear input buffer
        while (getchar() != '\n');
    }
    
    printf("Goal set to %.1f hours per day.\n\n", *goal);
}

// Function to get study hours for each day
void getStudyHours(float hours[], float goal) {
    char *dayNames[7] = {"Monday", "Tuesday", "Wednesday", "Thursday", 
                         "Friday", "Saturday", "Sunday"};
    
    printf("Enter hours studied for each day:\n");
    printf("(Enter 0 or negative to skip a day)\n\n");
    
    // Loop through 7 days
    for (int i = 0; i < 7; i++) {
        printf("%s: ", dayNames[i]);
        
        // Input validation - reject negative values (0 is allowed)
        while (scanf("%f", &hours[i]) != 1 || hours[i] < 0) {
            printf("Invalid input! Enter a valid number: ");
            while (getchar() != '\n');
        }
        
        // Instant feedback after each entry
        if (hours[i] >= goal) {
            printf("         --> Goal MET! Keep it up!\n");
        } else if (hours[i] > 0) {
            float shortBy = goal - hours[i];
            printf("         --> %.1f hrs short\n", shortBy);
        } else {
            printf("         --> No study logged\n");
        }
    }
    printf("\n");
}

// Function to calculate total hours and days goal was met
void calculateStats(float hours[], float goal, float *total, int *daysMet) {
    *total = 0;
    *daysMet = 0;
    
    // Loop through all 7 days
    for (int i = 0; i < 7; i++) {
        *total = *total + hours[i];
        
        // Count days where goal was met
        if (hours[i] >= goal) {
            *daysMet = *daysMet + 1;
        }
    }
}

// Function to display the weekly report
void displayReport(float hours[], float goal, float total, int daysMet) {
    char *dayNames[7] = {"Monday", "Tuesday", "Wednesday", "Thursday", 
                         "Friday", "Saturday", "Sunday"};
    
    // Calculate completion percentage
    float goalTotal = goal * 7;
    float completionPercent = (total / goalTotal) * 100;
    
    // Ensure percentage doesn't exceed 100% for display
    if (completionPercent > 100) {
        completionPercent = 100;
    }
    
    printLine(60);
    printf("                   WEEKLY REPORT\n");
    printLine(60);
    
    // Display table header
    printf("%-12s | Hours | Goal | Status\n", "Day");
    printf("%-12s-+-------+------+----------\n", "");
    
    // Display each day with formatted table
    for (int i = 0; i < 7; i++) {
        printf("%-12s | %.1f   | %.1f  | ", dayNames[i], hours[i], goal);
        
        // Status display
        if (hours[i] >= goal) {
            printf("MET ✓\n");
        } else if (hours[i] > 0) {
            printf("MISSED\n");
        } else {
            printf("---\n");
        }
    }
    
    printf("\n");
    printLine(60);
    
    // Summary statistics
    printf("Total studied        : %.1f / %.1f hours\n", total, goalTotal);
    printf("Days goal met        : %d out of 7\n", daysMet);
    printf("Completion Rate      : %.1f%%\n", completionPercent);
    
    printf("\n");
    
    // Performance grade based on completion percentage
    printf("Performance Grade    : ");
    
    // If-else conditions for grading
    if (completionPercent >= 90) {
        printf("⭐ A - OUTSTANDING! Crushing your goals!\n");
    } else if (completionPercent >= 75) {
        printf("⭐ B - GREAT! You're on track!\n");
    } else if (completionPercent >= 60) {
        printf("⭐ C - GOOD! A bit more effort needed!\n");
    } else if (completionPercent >= 40) {
        printf("⭐ D - FAIR! Push harder next week!\n");
    } else {
        printf("⭐ F - KEEP TRYING! You can do better!\n");
    }
    
    printLine(60);
}

// Helper function to print decorative lines
void printLine(int length) {
    for (int i = 0; i < length; i++) {
        printf("=");
    }
    printf("\n");
}