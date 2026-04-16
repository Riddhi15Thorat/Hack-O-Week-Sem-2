#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for cart item
struct Item {
    int id;
    char name[50];
    float price;
    int quantity;
    struct Item* next;
};

struct Item* head = NULL;

// Create item
struct Item* createItem(int id, char name[], float price, int quantity) {
    struct Item* newItem = (struct Item*)malloc(sizeof(struct Item));

    if (newItem == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newItem->id = id;
    strcpy(newItem->name, name);
    newItem->price = price;
    newItem->quantity = quantity;
    newItem->next = NULL;

    return newItem;
}

// Add item
void addItem() {
    int id, quantity;
    float price;
    char name[50];

    printf("\nEnter Item ID: ");
    scanf("%d", &id);

    printf("Enter Item Name: ");
    scanf(" %[^\n]", name);

    printf("Enter Price: ");
    scanf("%f", &price);

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    struct Item* newItem = createItem(id, name, price, quantity);
    if (newItem == NULL) return;

    if (head == NULL) {
        head = newItem;
    } else {
        struct Item* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newItem;
    }

    printf("Item added to cart successfully!\n");
}

// Remove item by ID
void removeItem() {
    if (head == NULL) {
        printf("\nCart is empty!\n");
        return;
    }

    int id;
    printf("\nEnter Item ID to remove: ");
    scanf("%d", &id);

    struct Item *temp = head, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        head = temp->next;
        free(temp);
        printf("Item removed successfully!\n");
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Item not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("Item removed successfully!\n");
}

// Display cart
void displayCart() {
    if (head == NULL) {
        printf("\nCart is empty!\n");
        return;
    }

    struct Item* temp = head;
    float total = 0;

    printf("\n========= SHOPPING CART =========\n");
    printf("%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Price", "Qty", "Total");
    printf("------------------------------------------------------------\n");

    while (temp != NULL) {
        float itemTotal = temp->price * temp->quantity;
        printf("%-5d %-20s %-10.2f %-10d %-10.2f\n",
               temp->id, temp->name, temp->price, temp->quantity, itemTotal);

        total += itemTotal;
        temp = temp->next;
    }

    printf("------------------------------------------------------------\n");
    printf("Grand Total: %.2f\n", total);
}

// Free memory
void freeCart() {
    struct Item* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Main
int main() {
    int choice;

    do {
        printf("\n====== SHOPPING CART MENU ======\n");
        printf("1. Add Item\n");
        printf("2. Remove Item by ID\n");
        printf("3. Display Cart\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addItem(); break;
            case 2: removeItem(); break;
            case 3: displayCart(); break;
            case 4:
                freeCart();
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}