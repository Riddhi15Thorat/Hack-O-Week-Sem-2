#include <stdio.h>
#include <string.h>

#define MAX 100
#define URL_SIZE 100

// Two stacks for browser navigation
char backStack[MAX][URL_SIZE];
char forwardStack[MAX][URL_SIZE];
int backTop = -1;
int forwardTop = -1;

// Function to push URL into a stack
void push(char stack[MAX][URL_SIZE], int *top, char url[]) {
    if (*top == MAX - 1) {
        printf("Stack Overflow! Cannot store more pages.\n");
        return;
    }
    (*top)++;
    strcpy(stack[*top], url);
}

// Function to pop URL from a stack
void pop(char stack[MAX][URL_SIZE], int *top, char url[]) {
    if (*top == -1) {
        strcpy(url, "");
        return;
    }
    strcpy(url, stack[*top]);
    (*top)--;
}

// Function to visit a new page
void visitPage(char url[]) {
    push(backStack, &backTop, url);

    // Clear forward history when new page is visited
    forwardTop = -1;

    printf("Visited: %s\n", url);
}

// Function to go back
void goBack() {
    if (backTop <= 0) {
        printf("No previous page available.\n");
        return;
    }

    char currentPage[URL_SIZE];
    pop(backStack, &backTop, currentPage);         // Remove current page
    push(forwardStack, &forwardTop, currentPage);  // Store it in forward stack

    printf("Moved Back to: %s\n", backStack[backTop]);
}

// Function to go forward
void goForward() {
    if (forwardTop == -1) {
        printf("No forward page available.\n");
        return;
    }

    char nextPage[URL_SIZE];
    pop(forwardStack, &forwardTop, nextPage);      // Get top from forward stack
    push(backStack, &backTop, nextPage);           // Put it back to back stack

    printf("Moved Forward to: %s\n", nextPage);
}

// Function to display current page (Peek)
void currentPage() {
    if (backTop == -1) {
        printf("No page is currently open.\n");
    } else {
        printf("Current Page: %s\n", backStack[backTop]);
    }
}

// Function to display browsing history
void displayHistory() {
    if (backTop == -1) {
        printf("Browsing history is empty.\n");
        return;
    }

    printf("\n--- Browsing History (Latest to Oldest) ---\n");
    for (int i = backTop; i >= 0; i--) {
        printf("%s\n", backStack[i]);
    }
}

// Main function
int main() {
    int choice;
    char url[URL_SIZE];

    while (1) {
        printf("\n========== Browser History Menu ==========\n");
        printf("1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Current Page\n");
        printf("5. Display History\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                fgets(url, URL_SIZE, stdin);
                url[strcspn(url, "\n")] = '\0'; // Remove newline from fgets
                visitPage(url);
                break;

            case 2:
                goBack();
                break;

            case 3:
                goForward();
                break;

            case 4:
                currentPage();
                break;

            case 5:
                displayHistory();
                break;

            case 6:
                printf("Exiting Browser History Program...\n");
                return 0;

            default:
                printf("Invalid choice! Please enter a valid option.\n");
        }
    }

    return 0;
}