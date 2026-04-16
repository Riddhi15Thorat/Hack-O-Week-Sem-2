#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOOK_FILE "books.dat"
#define TEMP_FILE "temp.dat"

struct Book {
    int id;
    char name[50];
    char author[50];
    char category[30];
    int quantity;
    int issued;
    char studentName[50];
    int issueDay, issueMonth, issueYear;
    int returnDay, returnMonth, returnYear;
};

void clearInputBuffer() {
    while (getchar() != '\n');
}

void login() {
    char username[20], password[20];

    printf("=========== ADMIN LOGIN ===========\n");
    printf("Enter Username: ");
    scanf("%19s", username);
    printf("Enter Password: ");
    scanf("%19s", password);

    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        printf("Login successful!\n");
    } else {
        printf("Invalid Username or Password!\n");
        exit(0);
    }
}

void addBook() {
    FILE *fp = fopen(BOOK_FILE, "rb+");
    struct Book b, temp;
    int duplicate = 0;

    // ✅ Create file if not exists
    if (fp == NULL) {
        fp = fopen(BOOK_FILE, "wb+");
        if (fp == NULL) {
            printf("Error opening file!\n");
            return;
        }
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &b.id);
    clearInputBuffer();

    rewind(fp);
    while (fread(&temp, sizeof(struct Book), 1, fp)) {
        if (temp.id == b.id) {
            duplicate = 1;
            break;
        }
    }

    if (duplicate) {
        printf("Book ID already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Book Name: ");
    fgets(b.name, sizeof(b.name), stdin);
    b.name[strcspn(b.name, "\n")] = 0;

    printf("Enter Author Name: ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = 0;

    printf("Enter Category: ");
    fgets(b.category, sizeof(b.category), stdin);
    b.category[strcspn(b.category, "\n")] = 0;

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);
    clearInputBuffer();

    b.issued = 0;
    strcpy(b.studentName, "None");
    b.issueDay = b.issueMonth = b.issueYear = 0;
    b.returnDay = b.returnMonth = b.returnYear = 0;

    fwrite(&b, sizeof(struct Book), 1, fp);
    fclose(fp);

    printf("Book added successfully!\n");
}

void displayBooks() {
    FILE *fp = fopen(BOOK_FILE, "rb");
    struct Book b;
    int found = 0;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n========== BOOK LIST ==========\n");

    while (fread(&b, sizeof(struct Book), 1, fp)) {
        printf("\nID: %d\nName: %s\nAuthor: %s\nCategory: %s\nAvailable: %d\nIssued: %d\nStudent: %s\n",
               b.id, b.name, b.author, b.category, b.quantity, b.issued, b.studentName);

        if (b.issueDay != 0) {
            printf("Issue Date: %02d/%02d/%04d\n", b.issueDay, b.issueMonth, b.issueYear);
            printf("Return Date: %02d/%02d/%04d\n", b.returnDay, b.returnMonth, b.returnYear);
        }

        printf("-----------------------------\n");
        found = 1;
    }

    if (!found) printf("No books available.\n");

    fclose(fp);
}

void searchBookById() {
    FILE *fp = fopen(BOOK_FILE, "rb");
    struct Book b;
    int id, found = 0;

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(struct Book), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("Name: %s\nAuthor: %s\nCategory: %s\nAvailable: %d\n",
                   b.name, b.author, b.category, b.quantity);
            found = 1;
            break;
        }
    }

    if (!found) printf("Book not found!\n");

    fclose(fp);
}

void deleteBook() {
    FILE *fp = fopen(BOOK_FILE, "rb");
    FILE *temp = fopen(TEMP_FILE, "wb");
    struct Book b;
    int id, found = 0;

    if (!fp || !temp) {
        printf("File error!\n");
        return;
    }

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(struct Book), 1, fp)) {
        if (b.id == id) {
            found = 1;
        } else {
            fwrite(&b, sizeof(struct Book), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(BOOK_FILE);
    rename(TEMP_FILE, BOOK_FILE);

    if (found) printf("Book deleted successfully!\n");
    else printf("Book not found!\n");
}

int main() {
    int choice;

    login();

    while (1) {
        printf("\n===== LIBRARY MENU =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Delete Book\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBookById(); break;
            case 4: deleteBook(); break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}