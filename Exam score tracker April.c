#include <stdio.h>

#define MAX_SCORE 100

int freq[MAX_SCORE + 1] = {0}; // Frequency array initialized to 0
int total_students = 0;

// Function to add a score dynamically
void updateScore(int score) {
    if (score >= 0 && score <= MAX_SCORE) {
        freq[score]++;
        total_students++;
        printf("Score %d added.\n", score);
    } else {
        printf("Invalid score! Must be between 0 and 100.\n");
    }
}

// Function to calculate Min, Max, and Mode using Linear Traversal
void calculateStats() {
    if (total_students == 0) {
        printf("No scores recorded yet.\n");
        return;
    }

    int min = -1, max = -1, mode = 0;
    int max_freq = 0;

    for (int i = 0; i <= MAX_SCORE; i++) {
        if (freq[i] > 0) {
            // Find Min (first index with count > 0)
            if (min == -1) min = i;
            
            // Find Max (keeps updating until the last index with count > 0)
            max = i;

            // Find Mode (index with highest count)
            if (freq[i] > max_freq) {
                max_freq = freq[i];
                mode = i;
            }
        }
    }

    printf("\n--- Exam Statistics ---\n");
    printf("Minimum Score: %d\n", min);
    printf("Maximum Score: %d\n", max);
    printf("Mode (Most Frequent): %d (appeared %d times)\n", mode, max_freq);
    printf("Total Students: %d\n", total_students);
}

int main() {
    // Dynamically adding scores
    updateScore(85);
    updateScore(92);
    updateScore(85);
    updateScore(70);
    updateScore(99);
    updateScore(70);
    updateScore(85);

    calculateStats();

    // Updating mid-session
    printf("\nAdding more scores...\n");
    updateScore(100);
    updateScore(65);

    calculateStats();

    return 0;
}