#include <stdio.h>
#include <string.h>

#define MAX 10

// Structure for Print Job
struct PrintJob {
    int jobId;
    char jobName[50];
    int pages;
};

// Queue array
struct PrintJob queue[MAX];
int front = -1, rear = -1;

// Check if queue is full
int isFull() {
    return rear == MAX - 1;
}

// Check if queue is empty
int isEmpty() {
    return (front == -1 || front > rear);
}

// Add print job (Enqueue)
void enqueue() {
    if (isFull()) {
        printf("\nPrint Queue is Full! Cannot add more jobs.\n");
        return;
    }

    struct PrintJob job;

    printf("\nEnter Job ID: ");
    scanf("%d", &job.jobId);
    getchar();

    printf("Enter Job Name: ");
    fgets(job.jobName, sizeof(job.jobName), stdin);
    job.jobName[strcspn(job.jobName, "\n")] = '\0';

    printf("Enter Number of Pages: ");
    scanf("%d", &job.pages);

    if (front == -1)
        front = 0;

    rear++;
    queue[rear] = job;

    printf("\nPrint Job Added Successfully!\n");
}

// Process print job (Dequeue)
void dequeue() {
    if (isEmpty()) {
        printf("\nNo print jobs in queue.\n");
        return;
    }

    printf("\nProcessing Print Job...\n");
    printf("Job ID   : %d\n", queue[front].jobId);
    printf("Job Name : %s\n", queue[front].jobName);
    printf("Pages    : %d\n", queue[front].pages);

    front++;

    // Reset queue if all jobs processed
    if (front > rear) {
        front = rear = -1;
    }
}

// View next print job (Peek)
void peek() {
    if (isEmpty()) {
        printf("\nNo print jobs in queue.\n");
        return;
    }

    printf("\nNext Print Job:\n");
    printf("Job ID   : %d\n", queue[front].jobId);
    printf("Job Name : %s\n", queue[front].jobName);
    printf("Pages    : %d\n", queue[front].pages);
}

// Display all print jobs
void displayQueue() {
    if (isEmpty()) {
        printf("\nPrint Queue is empty.\n");
        return;
    }

    printf("\n================ CURRENT PRINT QUEUE ================\n");
    printf("%-10s %-20s %-10s\n", "Job ID", "Job Name", "Pages");
    printf("-----------------------------------------------------\n");

    for (int i = front; i <= rear; i++) {
        printf("%-10d %-20s %-10d\n",
               queue[i].jobId,
               queue[i].jobName,
               queue[i].pages);
    }
}

// Count pending jobs
void countJobs() {
    if (isEmpty()) {
        printf("\nTotal Pending Jobs: 0\n");
    } else {
        printf("\nTotal Pending Jobs: %d\n", rear - front + 1);
    }
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n========== ADVANCED PRINT QUEUE MENU ==========\n");
        printf("1. Add Print Job (Enqueue)\n");
        printf("2. Process Print Job (Dequeue)\n");
        printf("3. View Next Print Job (Peek)\n");
        printf("4. Display All Print Jobs\n");
        printf("5. Count Pending Jobs\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enqueue();
                break;

            case 2:
                dequeue();
                break;

            case 3:
                peek();
                break;

            case 4:
                displayQueue();
                break;

            case 5:
                countJobs();
                break;

            case 6:
                printf("\nExiting Advanced Print Queue Program...\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}