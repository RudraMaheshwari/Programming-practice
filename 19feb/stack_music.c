#include<stdio.h>
#include<stdlib.h>
#define MAX 100

typedef struct{
    char **song;
    int top;
    int size;
}Stack;

// Stack *create_stack(char **song){
//     Stack *stack = (Stack *)malloc(sizeof(Stack));
//     stack->song = (char **)malloc(MAX * sizeof(char *));
//     for(int i=0;i<MAX;i++){
//         stack->song[i] = (char *)malloc(MAX *sizeof(char));
//         strcpy(stack->song,song);
//     }
//     stack
// }

void push(){
    Stack *stack = (stack)malloc(sizeof(stack));
    stack->song = (char **)malloc(50 *sizeof(char *));
    for(int i=0;i<50;i++){
        stack->song[i] == 
    }
}

int main(){

    int choice,no_of_op;
    scanf("%d",&no_of_op);
    while(no_of_op){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            push();
            break;

            case 2:
            pop();
            break;

            case 3:
            peek();
            break;

            case 4:
            return 0;
        }
        no_of_op--;
    }
    return 0;
}