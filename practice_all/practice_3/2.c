#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void append(char **stack, int *top) {
    char append_input[1001];
    fgets(append_input, 1001, stdin);
    int input_length = strlen(append_input);
    if (append_input[input_length - 1] == '\n') {
        append_input[input_length - 1] = '\0';
    }

    stack[*top + 1] = (char *)malloc((strlen(stack[*top]) + strlen(append_input) + 1) * sizeof(char));
    strcpy(stack[*top + 1], stack[*top]);
    strcat(stack[*top + 1], append_input);
}

void delete(char **stack, int *top, int delete_char) {
    int length = strlen(stack[*top]);
    if (delete_char > length) {
        delete_char = length;
    }
    stack[*top + 1] = (char *)malloc((length - delete_char + 1) * sizeof(char));
    for (int index = 0; index < length - delete_char; index++) {
        stack[*top + 1][index] = stack[*top][index];
    }
    stack[*top + 1][length - delete_char] = '\0';
}

void print_char_at_index(char **stack, int top, int index) {
    if (index > 0 && index <= strlen(stack[top])) {
        printf("%c\n", stack[top][index - 1]);
    }
}

int main() {
    int choice, no_of_operations, top = 0, delete_char, char_index;
    scanf("%d", &no_of_operations);
    getchar();

    if (no_of_operations > 1000000) {
        return 1;
    }

    char **stack = (char **)malloc((no_of_operations + 1) * sizeof(char *)); 
    stack[0] = (char *)malloc(1 * sizeof(char));
    stack[0][0] = '\0';  

    while (no_of_operations--) {
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                append(stack, &top);
                top++;
                break;
            case 2:
                scanf("%d", &delete_char);
                getchar();
                delete(stack, &top, delete_char);
                top++;
                break;
            case 3:
                scanf("%d", &char_index);
                getchar();
                print_char_at_index(stack, top, char_index);
                break;
            case 4:
                if (top > 0) {
                    free(stack[top]);
                    top--; 
                }
                break;
            default:
                return -1;
        }
    }

    for (int i = 0; i <= top; i++) {
        free(stack[i]);
    }
    free(stack);

    return 0;
}
