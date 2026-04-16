#include <stdio.h>
#include <string.h>

#define MAX 100

struct Stack {
    char actions[MAX][100];
    int top;
};

// Initialize stack
void init(struct Stack *s) {
    s->top = -1;
}

// Push into stack
void push(struct Stack *s, char action[]) {
    if (s->top < MAX - 1) {
        strcpy(s->actions[++s->top], action);
    }
}

// Pop from stack
char* pop(struct Stack *s) {
    if (s->top >= 0) {
        return s->actions[s->top--];
    }
    return NULL;
}

// Display stack from top to bottom
void display(struct Stack *s) {
    int i;
    printf("\n=========== CURRENT TASKS ===========\n");

    if (s->top == -1) {
        printf("No actions available\n");
    } else {
        for (i = s->top; i >= 0; i--) {
            printf("%d. %s\n", s->top - i + 1, s->actions[i]);
        }
    }

    printf("====================================\n");
}

int main() {
    struct Stack undoStack, redoStack;
    char *last;

    init(&undoStack);
    init(&redoStack);

    // Add actions
    push(&undoStack, "Edit Task 1");
    push(&undoStack, "Delete Task 2");
    push(&undoStack, "Add Task 3");

    printf("Actions added successfully!\n");
    display(&undoStack);

    // Undo operation
    last = pop(&undoStack);
    if (last != NULL) {
        push(&redoStack, last);
        printf("\nUndo performed: %s\n", last);
    } else {
        printf("\nNothing to undo!\n");
    }

    display(&undoStack);

    // Redo operation
    last = pop(&redoStack);
    if (last != NULL) {
        push(&undoStack, last);
        printf("\nRedo performed: %s\n", last);
    } else {
        printf("\nNothing to redo!\n");
    }

    display(&undoStack);

    return 0;
}