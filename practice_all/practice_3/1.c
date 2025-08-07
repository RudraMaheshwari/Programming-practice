#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int string_length(char *string){
    int length =0;
    while(string[length] != '\0'){
        length++;
    }
    return length;
}

void append(char *string, int *stack, int *top){
    char append_input[100];
    scanf("%[^\n]s",append_input);
    int length = string_length(string);
    stack[++(*top)] = length;
    strcat(string,append_input);
}

void print(char *string){
    printf("%s\n", string);
}

int main(){
    int choice,no_of_operations, top =-1, capacity = 1024;
    scanf("%d",&no_of_operations);
    if(no_of_operations > 1000000){
        return 1;
    }
    
    char *string= (char *)malloc(capacity * sizeof(char));
    scanf("%s",string);
    // getchar();
    // char c;
    // while (1) {
    //     c = getchar();
    //     if(c == '\n' || c == EOF){
    //         break;
    //     }
    //     if(length + 1 >= capacity){
    //         capacity *= 2;
    //         char *new_string = (char *)realloc(string, capacity * sizeof(char));
    //         if(new_string == NULL){
    //             free(string);
    //             return 1;
    //         }
    //         string = new_string;
    //     }
    //     string[length++] = c;
    // }
    // string[length] = '\0';
    
    int *stack = (int *)malloc(capacity * sizeof(int));
    for(int index =0;index < no_of_operations;index++){
        scanf("%d",&choice);
        switch(choice){
            case 1:
                append(string,stack,&top);
                break;
            // case 2:
            //     delete();
            //     break;
            case 2:
                print(string);
                break;
            // case 4:
            //     undo();
            //     break;              
        }
    }
    return 0;
}


void delete(char *string, int *stack, int *top) {
    if (*top == -1) return;
    int length = stack[(*top)--];
    string[length] = '\0';
}



void undo(char *string, int *stack, int *top) {
    if (*top == -1) return;
    int length = stack[(*top)--];
    string[length] = '\0';
}
