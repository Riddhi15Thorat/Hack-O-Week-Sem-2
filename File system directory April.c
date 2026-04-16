#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char name[50];
    struct Node *left;  // Sub-folder
    struct Node *right; // Sibling-folder
};

// Create a new folder
struct Node* createFolder(char name[]) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->name, name);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Traversal: Pre-order (Root, Left, Right) - Great for listing hierarchy
void preOrder(struct Node* root) {
    if (root == NULL) return;
    printf("%s -> ", root->name);
    preOrder(root->left);
    preOrder(root->right);
}

// Traversal: In-order (Left, Root, Right)
void inOrder(struct Node* root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%s -> ", root->name);
    inOrder(root->right);
}

// Traversal: Post-order (Left, Right, Root) - Great for deleting folders
void postOrder(struct Node* root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%s -> ", root->name);
}

int main() {
    /* Let's build this hierarchy:
       C: (Root)
        |-- Users
        |    |-- Downloads
        |-- ProgramFiles
    */

    struct Node* root = createFolder("C:");
    
    // Level 1
    root->left = createFolder("Users");
    root->left->right = createFolder("ProgramFiles");

    // Level 2 (Inside Users)
    root->left->left = createFolder("Downloads");

    printf("--- File System Contents ---\n");
    
    printf("\nPre-order (Hierarchy View):\n");
    preOrder(root);
    
    printf("\n\nIn-order (Structural View):\n");
    inOrder(root);
    
    printf("\n\nPost-order (Deletion Path):\n");
    postOrder(root);
    
    printf("\n");
    return 0;
}