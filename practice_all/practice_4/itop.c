#include <stdio.h>
#include <stdlib.h>

// Function to push an element onto the stack
void push(char *stack, int *top, char ch) {
    if (*top == 100 - 1) {
        printf("Stack Overflow.\n");
        return;
    }
    stack[++(*top)] = ch;
}

// Function to pop an element from the stack
char pop(char *stack, int *top) {
    if (*top == -1) {
        printf("Stack Underflow.\n");
        return -1; // Return an invalid character on underflow
    }
    return stack[(*top)--];
}

// Function to check the precedence of operators
int precedence(char ch) {
    if (ch == '*' || ch == '/') {
        return 2;
    } else if (ch == '+' || ch == '-') {
        return 1;
    }
    return 0;
}

int main() {
    int top = -1;
    char *input = (char *)malloc(100 * sizeof(char));
    if (!input) {
        return 1;
    }
    scanf("%[^\n]s", input); // Read the entire input until a newline character
    
    char *result = (char *)malloc(100 * sizeof(char));
    if (!result) {
        free(input);
        return 1;
    }

    char *stack = (char *)malloc(100 * sizeof(char));
    // if (!stack) {
    //     free(input);
    //     free(result);
    //     return 1;
    // }

    int index = 0, result_index = 0;

    // Process the input expression character by character
    while (input[index] != '\0') {
        char current = input[index];

        // If the character is an operand (alphabetical), add it to the result
        if ((current >= 'A' && current <= 'Z') || (current >= 'a' && current <= 'z')) {
            result[result_index++] = current;
        }
        // If the character is an opening parenthesis, push it to the stack
        else if (current == '(') {
            push(stack, &top, current);
        }
        // If the character is a closing parenthesis, pop from the stack to result until '(' is found
        else if (current == ')') {
            while (top != -1 && stack[top] != '(') {
                result[result_index++] = pop(stack, &top);
            }
            pop(stack, &top); // Pop '(' from stack
        }
        // If the character is an operator, pop higher or equal precedence operators from the stack
        else if (current == '*' || current == '/' || current == '+' || current == '-') {
            while (top != -1 && precedence(stack[top]) >= precedence(current)) {
                result[result_index++] = pop(stack, &top);
            }
            push(stack, &top, current);
        }
        
        index++;
    }

    // Pop all remaining operators from the stack to the result
    while (top != -1) {
        result[result_index++] = pop(stack, &top);
    }

    result[result_index] = '\0'; // Null-terminate the result string

    // Output the result (postfix expression)
    printf("Postfix Expression: %s\n", result);

    // Free allocated memory
    free(input);
    free(result);
    free(stack);

    return 0;
}
