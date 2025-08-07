#include<stdio.h>

void push_recursive(int stack[100],int *top,int data){
    if(*top == -1){
        *top = 0;
        stack[*top] = data;
        return;
    }
    int value = stack[*top];
    (*top)--;
    push_recursive(stack,top,data);
    (*top)++;
    stack[*top] = value;
}

void push(int stack[100],int *top,int stack_size,int data){
    if(*top == stack_size -1){
        printf("None\n");
    }
    push_recursive(stack,top,data);
}

void delete(int stack[100],int *top){
    if(*top == -1){
        printf("None\n");
    }
    int value = stack[*top];
    printf("%d\n",value);
    (*top)--;
}

void peek(int stack[100],int *top){
    if(*top == -1){
        printf("Empty List\n");
    }
    printf("%d\n",stack[*top]);
}

void is_empty(int stack[100], int *top){
    if(*top == -1){
        printf("True\n");
    } else{
        printf("False\n");
    }
}

void size(int stack[100],int *top){
    int count =0;
    for(int i=0;i<=*top;i++){
        count++;
    }
    printf("%d\n",count);
}

int main(){
    int stack_size = 100;
    int stack[stack_size];
    int no_of_op,choice,top = -1,data;
    scanf("%d",&no_of_op);
    while(no_of_op)
    {
        scanf("%d",&choice);
        switch(choice){
            case 1:
            scanf("%d",&data);
            push(stack,&top,stack_size,data);
            break;
            case 2:
            delete(stack,&top);
            break;
            case 3:
            peek(stack,&top);
            break;
            case 4:
            is_empty(stack,&top);
            break;
            case 5:
            size(stack,&top);
            break;
        }
        no_of_op--;
    }
}