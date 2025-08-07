#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void enqueue_1(int value,int *queue_1,int *front1,int *rear1,int *queue_size){
    if(*rear1 == (*queue_size)-1){
        printf("Overflow.\n");
        return;
    } else if(*front1 == -1 && *rear1 == -1){
        *front1 = *rear1 = 0;
        queue_1[*rear1] = value;
    } else{
        (*rear1)++;
        queue_1[*rear1] = value;
    }
}

void enqueue_2(int value,int *queue_2,int *front2,int *rear2,int *queue_size){
    if(*rear2 == (*queue_size)-1){
        printf("Overflow.\n");
        return;
    } else if(*front2 == -1 && *rear2 == -1){
        *front2 = *rear2 = 0;
        queue_2[*rear2] = value;
    } else{
        (*rear2)++;
        queue_2[*rear2] = value;
    }
}

int dequeue1(int *queue_1,int *front1){
    return  queue_1[(*front1)++];
}

int dequeue2(int *queue_2,int *front2){
    return  queue_2[(*front2)++];
}

void push(int *queue_1,int *front1,int *rear1, int *queue_size){
    int data;
    printf("Enter data to be pushed in stack:\n");
    scanf("%d",&data);
    enqueue_1(data,queue_1,front1,rear1,queue_size);
    printf("Pushed Element is %d.\n",queue_1[*rear1]);
}

void pop(int *queue_1,int *front1,int *rear1,int *queue2,int *front2,int *rear2,int *queue_size){
    if(*front1 == -1 && *rear1 == -1 ){
        printf("Underflow.\n");
        return;
    }
    while(*front1 != *rear1){
        enqueue_2(dequeue1(queue_1,front1),queue2,front2,rear2,queue_size);
    }
    int data = dequeue1(queue_1,front1);
    printf("Popped Element is: %d.\n",data);
    while(*front2 <= *rear2){
        enqueue_1(dequeue2(queue2, front2), queue_1, front1, rear1, queue_size);
    }
}

void peek(int *queue1,int *front1,int *rear1,int *queue2,int *front2,int *rear2,int *queue_size){
    if(*front1 == -1 && *rear1 == -1 ){
        printf("Underflow.\n");
        return;
    }
    while(*front1 != *rear1){
        enqueue_2(dequeue1(queue1,front1),queue2,front2,rear2,queue_size);
    }
    int data = queue1[*front1];
    printf("Top Element is: %d.\n",data);
    enqueue_2(dequeue1(queue1, front1), queue2, front2, rear2, queue_size);
    while(*front2 <= *rear2){
        enqueue_1(dequeue2(queue2, front2), queue1, front1, rear1, queue_size);
    }
}

void display(int *queue1,int *front1,int *rear1){
    int count =0;
    if(*front1 == -1 && *rear1 == -1){
        printf("Underflow.\n");
        return;
    }
    for(int i = *front1 ;i<*rear1 +1;i++){
        printf("%d ",queue1[i]);
        count++;
    }
    printf("\nSize of stack is:%d\n",count);
}

int main(){
    int queue_size,front1=-1,rear1=-1,front2=-1,rear2=-1;
    int choice;
    printf("Enter Stack Size:\n");
    scanf("%d",&queue_size);
    int *queue_1 = (int *)malloc(queue_size * sizeof(int));
    if(!queue_1){
        return 1;
    }
    int *queue_2 = (int *)malloc(queue_size * sizeof(int));
    if(!queue_2){
        free(queue_2);
        return 1;
    }
    while(1){
        printf("Stack Operations:\n");
        printf("1.Push\n2.Pop.\n3.Peek.\n4.Display.\n5.Exit.\nEnter your choice.\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            push(queue_1,&front1,&rear1,&queue_size);
            break;
            case 2:
            pop(queue_1,&front1,&rear1,queue_2,&front2,&rear2,&queue_size);
            break;
            case 3:
            peek(queue_1,&front1,&rear1,queue_2,&front2,&rear2,&queue_size);
            break;
            case 4:
            display(queue_1,&front1,&rear1);
            break;
            case 5:
            free(queue_1);
            free(queue_2);
            return 1;
        }
    }
    free(queue_1);
    free(queue_2);
    return 0;
}