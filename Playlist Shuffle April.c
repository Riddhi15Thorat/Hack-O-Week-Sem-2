#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Song {
    char title[50];
    struct Song* next;
    struct Song* prev;
};

struct Song* head = NULL;

// 1. Add song to the end (Append)
void addToEnd(char title[]) {
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    strcpy(newSong->title, title);
    newSong->next = NULL;

    if (head == NULL) {
        newSong->prev = NULL;
        head = newSong;
        return;
    }

    struct Song* temp = head;
    while (temp->next != NULL) temp = temp->next;

    temp->next = newSong;
    newSong->prev = temp;
}

// 2. Add song to the front (Prepending)
void addToFront(char title[]) {
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    strcpy(newSong->title, title);
    newSong->next = head;
    newSong->prev = NULL;

    if (head != NULL) head->prev = newSong;
    head = newSong;
}

// 3. Delete song by position
void deleteAtPosition(int pos) {
    if (head == NULL) return;
    struct Song* temp = head;

    for (int i = 1; temp != NULL && i < pos; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position out of bounds.\n");
        return;
    }

    if (temp == head) head = temp->next;
    if (temp->next != NULL) temp->next->prev = temp->prev;
    if (temp->prev != NULL) temp->prev->next = temp->next;

    printf("Deleted: %s\n", temp->title);
    free(temp);
}

// 4. Reverse the list (Shuffle/Reverse Mode)
void reversePlaylist() {
    struct Song* temp = NULL;
    struct Song* current = head;

    while (current != NULL) {
        // Swap pointers
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        // Move to next node (which is now stored in 'prev' due to swap)
        current = current->prev;
    }

    if (temp != NULL) head = temp->prev;
    printf("Playlist Reversed/Shuffled.\n");
}

void displayPlaylist() {
    struct Song* temp = head;
    printf("Current Playlist: ");
    while (temp != NULL) {
        printf("[%s] <-> ", temp->title);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    addToEnd("Song A");
    addToEnd("Song B");
    addToEnd("Song C");
    addToFront("Song Start");
    
    displayPlaylist();

    deleteAtPosition(2); // Deletes Song A
    displayPlaylist();

    reversePlaylist();
    displayPlaylist();

    return 0;
}