#include <stdio.h>

#define SIZE 5 // Maximum capacity of the ATM lobby

int queue[SIZE];
int front = -1;
int rear = -1;

// Check if the queue is full
int isFull() {
    if ((front == (rear + 1) % SIZE)) {
        return 1;
    }
    return 0;
}

// Check if the queue is empty
int isEmpty() {
    if (front == -1) {
        return 1;
    }
    return 0;
}

// Add a customer to the queue (Enqueue)
void joinQueue(int customerID) {
    if (isFull()) {
        printf("Lobby Full! Customer %d cannot enter.\n", customerID);
    } else {
        if (front == -1) front = 0; // Initialize front for the first customer
        rear = (rear + 1) % SIZE;   // Circularly increment rear
        queue[rear] = customerID;
        printf("Customer %d joined the queue.\n", customerID);
    }
}

// Remove customer after they finish their transaction (Dequeue)
void leaveQueue() {
    if (isEmpty()) {
        printf("The queue is empty. No customers to serve.\n");
    } else {
        printf("Customer %d finished their transaction and left.\n", queue[front]);
        if (front == rear) {
            // If it was the last customer, reset the queue pointers
            front = -1;
            rear = -1;
        } else {
            front = (front + 1) % SIZE; // Circularly increment front
        }
    }
}

// Display the current state of the queue
void displayStatus() {
    if (isEmpty()) {
        printf("Queue is currently empty.\n");
        return;
    }
    printf("Current ATM Queue: ");
    int i = front;
    while (1) {
        printf("[%d] ", queue[i]);
        if (i == rear) break;
        i = (i + 1) % SIZE;
    }
    printf("\n------------------------------------\n");
}

int main() {
    printf("--- ATM QUEUE MANAGEMENT SYSTEM ---\n\n");

    // 1. Fill the lobby to capacity
    joinQueue(101);
    joinQueue(102);
    joinQueue(103);
    joinQueue(104);
    joinQueue(105);
    displayStatus();

    // 2. Try to add a customer when full
    joinQueue(106); // This will fail

    // 3. Serve a customer to create space
    leaveQueue(); // Customer 101 leaves

    // 4. Circularly add the next customer
    // Customer 106 will now take the space previously occupied by 101
    joinQueue(106); 
    
    displayStatus();

    return 0;
}