#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct {
    char **song;  // Array of song names (strings)
    int top;      // Tracks the top of the stack
    int size;     // Maximum size of the stack
} Stack;

// Function to push a song onto the stack
void push(Stack *stack, const char *song_name) {
    if (stack->top == stack->size - 1) {
        printf("Stack is full!\n");
        return;
    }
    stack->top++;
    stack->song[stack->top] = (char*)malloc(strlen(song_name) + 1);  // Allocate memory for the song
    strcpy(stack->song[stack->top], song_name);  // Copy song name to stack
    printf("Song '%s' added to the stack.\n", song_name);
}

// Function to pop a song from the stack
void pop(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Song '%s' removed from the stack.\n", stack->song[stack->top]);
    free(stack->song[stack->top]);  // Free the memory allocated for the song
    stack->top--;
}

// Function to peek at the top song of the stack
void peek(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Top song is: %s\n", stack->song[stack->top]);
}

int main() {
    int choice, no_of_op;
    scanf("%d", &no_of_op);

    Stack stack;
    stack.size = 5;  // Set the stack size (can be changed based on requirement)
    stack.top = -1;
    stack.song = (char**)malloc(sizeof(char*) * stack.size);  // Allocate memory for song pointers

    while (no_of_op--) {
        scanf("%d", &choice);
        switch(choice) {
            case 1: {
                char song_name[100];
                scanf(" %[^\n]%*c", song_name);  // Read a full song name (with spaces)
                push(&stack, song_name);
                break;
            }
            case 2:
                pop(&stack);
                break;
            case 3:
                peek(&stack);
                break;
            case 4:
                // Free all allocated memory and exit
                for (int i = 0; i <= stack.top; i++) {
                    free(stack.song[i]);
                }
                free(stack.song);
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }

    // Free all allocated memory before exiting
    for (int i = 0; i <= stack.top; i++) {
        free(stack.song[i]);
    }
    free(stack.song);
    
    return 0;
}
