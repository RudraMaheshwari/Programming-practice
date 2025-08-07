#include <stdio.h>
#include<stdlib.h>

void push(int *stack,int stack_size,int *top,int value){
    if(*top == stack_size -1){
        printf("Over.\n");
        return;
    }
    (*top)++;
    stack[*top] = value;
}

int pop(int *stack,int *top){
    if(*top == -1){
        return 1;
    }
    return stack[(*top)--];
}

void sort_integer(int *stack,int number,int *top,int stack_size){
    if(*top == -1 ||(*top != -1 && stack[*top] < number)){
        push(stack,stack_size,top,number);
        return;
    }
    int new_num = pop(stack,top);
    sort_integer(stack,number,top,stack_size);
    push(stack,stack_size,top,new_num);
}

void sort_stack(int *stack,int *top,int stack_size){
    if(*top == -1){
        return;
    }
    int number = pop(stack,top);
    sort_stack(stack,top,stack_size);
    
    sort_integer(stack,number,top,stack_size);
}

void display(int *stack,int *top){
    for(int i=0;i<=*top;i++){
        printf("%d ",stack[i]);
    }
    printf("\n");
}

int main()
{
    int stack_size,top =-1;
    scanf("%d",&stack_size);
    int *stack = (int *)malloc(stack_size * sizeof(int));
    if(!stack){
        return 1;
    }
    int choice,data;
    while(1){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            printf("Enter data :\n");
            scanf("%d",&data);
            push(stack,stack_size,&top,data);
            break;
            
            case 2:
            sort_stack(stack,&top,stack_size);
            display(stack,&top);
            break;
            
            case 3:
            return 0;
            
            default:
            printf("Invalid Choice\n");
        }
    }
    free(stack);
    return 0;
}