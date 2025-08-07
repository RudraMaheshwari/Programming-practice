#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 100

typedef struct{
    char song[MAX][MAX];
    int top;
}Stack;

void parsing(char *input,char *command,char *song){
    sscanf(input,"%s %[^\n]",command,song);
}

void init_stack(Stack *stack){
    stack->top = -1;
}

void push(Stack *stack,const char *song){
    if(stack->top == MAX-1){
        printf("List is Full.\n");
        return;
    }
    stack->top++;
    strcpy(stack->song[stack->top], song);
    printf("Song Added: %s\n", stack->song[stack->top]);
}

void undo(Stack *stack){
    if(stack->top == -1){
        printf("Empty song List.\n");
        return;
    }
    printf("Undoing Song: %s\n", stack->song[stack->top]);
    stack->top--;
}

void peek(Stack *stack){
    if(stack->top == -1){
        printf("Empty song List.\n");
        return;
    }
    printf("Current Playing Song: %s\n", stack->song[stack->top]);
}

int main(){
    int n;
    scanf("%d ",&n);
    char input[100];
    char song[100];
    char command[100];
    Stack stack;
    init_stack(&stack);
    for(int i=0;i<n;i++){
        fgets(input,100,stdin);
        input[strcspn(input,"\n")]='\0';
        parsing(input,command,song);
        if(strcmp(command,"ADD") == 0){
            push(&stack,song);
        } else if (strcmp(command,"DELETE")==0){
            undo(&stack);
        } else if(strcmp(command,"PEEK")==0){
            peek(&stack);
        } else if(strcmp(command,"EXIT")==0){
            return 0;
        } else{
            printf("Invalid Command.\n");
        }
    }
    return 0;
}