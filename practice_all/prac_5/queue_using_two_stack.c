#include<stdio.h>
#include<stdlib.h>

void push(int *stack,int *top,int *stack_size,int value){
    if(*top == (*stack_size)-1){
        printf("Overflow.\n");
    }
    (*top)++;
    stack[*top]=value;
}

int pop(int *stack,int*top){
    return stack[(*top)--];
}

void enqueue(int *stack1,int *top1,int *stack_size){
    int data;
    printf("Enter data want to insert at rare:\n");
    scanf("%d",&data);
    if(*top1 == (*stack_size)-1){
        printf("Overflow.\n");
    }
    push(stack1,top1,stack_size,data);
    printf("Pushed Element at rare is:%d \n",stack1[*top1]);
}

void dequeue(int *stack1,int *stack2,int *top1,int *top2,int *stack_size){
    if(*top1 == -1){
        printf("Underflow.\n");
        return;
    }
    while(*top1 != -1){
        push(stack2,top2,stack_size,pop(stack1,top1));
    }
    int data = pop(stack2,top2);
    printf("Element removed from front is: %d\n",data);
    while(*top2 != -1){
        push(stack1,top1,stack_size,pop(stack2,top2));
    }
}

void peek(int *stack1,int *stack2,int *top1,int *top2,int *stack_size){
    if(*top1 == -1){
        printf("Underflow.\n");
        return;
    }
    while(*top1 != -1){
        push(stack2,top2,stack_size,pop(stack1,top1));
    }
    printf("Element at front is: %d\n",stack2[*top2]);
    while(*top2 != -1){
        push(stack1,top1,stack_size,pop(stack2,top2));
    }
}

void display(int *stack1,int *top1){
    int size =0;
    if(*top1 == -1){
        printf("Empty Queue.\n");
    }
    for(int i = 0;i <=*top1;i++){
        printf("%d ",stack1[i]);
        size++;
    }
    printf("\nQueue Size is: %d\n",size);
}

int main(){
    int choice,top1 = -1,top2 =-1,stack_size;
    printf("Enter Queue Size:\n");
    scanf("%d",&stack_size);
    int *stack1 = (int *)malloc(stack_size * sizeof(int));
    if(!stack1){
        return 1;
    }
    int *stack2 = (int *)malloc(stack_size * sizeof(int));
    if(!stack2){
        free(stack1);
        return 1;
    }
    while(1){
        printf("Queue implementation:\n");
        printf("1.Enqueue\n2.Dequeue.\n3.Peek.\n4.Display.\n5.Exit.\nEnter Your Choice:\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            enqueue(stack1,&top1,&stack_size);
            break;
            case 2:
            dequeue(stack1,stack2,&top1,&top2,&stack_size);
            break;
            case 3:
            peek(stack1,stack2,&top1,&top2,&stack_size);
            break;
            case 4:
            display(stack1,&top1);
            break;
            case 5:
            free(stack1);
            free(stack2);
            return 1;
        }
    }
    free(stack1);
    free(stack2);
    return 0;
}