#include <stdio.h>
#include <string.h>

#define MAX 100

struct Contact {
    char name[50];
    char phone[20];
};

struct Contact contacts[MAX];
int n = 0;

// Remove newline from fgets input
void removeNewline(char str[]) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Function to sort contacts alphabetically
void sortContacts() {
    int i, j;
    struct Contact temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(contacts[i].name, contacts[j].name) > 0) {
                temp = contacts[i];
                contacts[i] = contacts[j];
                contacts[j] = temp;
            }
        }
    }
}

// Function to add contact
void addContact() {
    if (n >= MAX) {
        printf("\nContact book is full!\n");
        return;
    }

    getchar(); // clear newline left by scanf

    printf("\nEnter name: ");
    fgets(contacts[n].name, sizeof(contacts[n].name), stdin);
    removeNewline(contacts[n].name);

    printf("Enter phone number: ");
    fgets(contacts[n].phone, sizeof(contacts[n].phone), stdin);
    removeNewline(contacts[n].phone);

    n++;
    sortContacts();

    printf("\nContact added successfully!\n");
}

// Function to display contacts
void displayContacts() {
    int i;

    if (n == 0) {
        printf("\nNo contacts available!\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    for (i = 0; i < n; i++) {
        printf("%d. %s - %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

// Binary Search
int binarySearch(char target[]) {
    int low = 0, high = n - 1, mid, result;

    while (low <= high) {
        mid = (low + high) / 2;
        result = strcmp(contacts[mid].name, target);

        if (result == 0)
            return mid;
        else if (result < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

// Search contact
void searchContact() {
    char searchName[50];
    int index;

    if (n == 0) {
        printf("\nNo contacts to search!\n");
        return;
    }

    getchar(); // clear newline left by scanf

    printf("\nEnter name to search: ");
    fgets(searchName, sizeof(searchName), stdin);
    removeNewline(searchName);

    index = binarySearch(searchName);

    if (index != -1) {
        printf("\nContact found!\n");
        printf("Name: %s\n", contacts[index].name);
        printf("Phone: %s\n", contacts[index].phone);
    } else {
        printf("\nContact not found!\n");
    }
}

int main() {
    int choice;

    do {
        printf("\n===== Contact Book Menu =====\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                displayContacts();
                break;
            case 3:
                searchContact();
                break;
            case 4:
                printf("\nExiting program...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}