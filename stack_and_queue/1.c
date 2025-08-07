#include<stdio.h>
#include<stdlib.h>

int stack_size, *queue_1, *queue_2, front_1 = -1, rear_1 = -1, front_2 = -1, rear_2 = -1, count = 0;

void swap(int *first, int *second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

void enqueue_in_queue1(int value) {
    if (rear_1 == stack_size - 1) {
        printf("Overflow.\n");
    } else if (front_1 == -1 && rear_1 == -1) {
        front_1 = rear_1 = 0;
        queue_1[rear_1++] = value;
    } else {
        queue_1[++rear_1] = value;
    }
}

void enqueue_in_queue2(int value) {
    if (rear_2 == stack_size - 1) {
        printf("Overflow.\n");
    } else if (front_2 == -1 && rear_2 == -1) {
        front_2 = rear_2 = 0;
        queue_2[rear_2++] = value;
    } else {
        queue_2[++rear_2] = value;
    }
}

int dequeue_in_queue1() {
    return queue_1[front_1++];
}

int dequeue_in_queue2() {
    return queue_2[front_2++];
}

void push_to_stack(int value) {
    enqueue_in_queue1(value);
    count++;
    printf("Element pushed to stack.\n");
}

void pop_in_stack() {
    if (count == 0) {
        printf("Stack is Empty.\n");
        return;
    }
    while (front_1 != rear_1) {
        enqueue_in_queue2(dequeue_in_queue1());
    }
    printf("Deleted element is: %d\n", dequeue_in_queue1());
    count--;
    swap(&front_1, &front_2);
    swap(&rear_1, &rear_2);
}

void peek_in_stack() {
    if (count == 0) {
        printf("Stack is Empty.\n");
    } else {
        printf("Element at top is: %d\n", queue_1[rear_1]);
    }
}

void is_empty() {
    if (count == 0) {
        printf("Stack is Empty.\n");
    } else {
        printf("Stack is not empty.\n");
    }
}

void size_of_stack() {
    printf("Stack is: ");
    for (int index = rear_1; index >= front_1; index--) {
        printf("%d ", queue_1[index]);
    }
    printf("\nSize of stack is: %d\n", count);
}

int main() {
    int choice, data_value;
    printf("Enter Stack Size:\n");
    scanf("%d", &stack_size);
    queue_1 = (int *)malloc(stack_size * sizeof(int));
    if (!queue_1) {
        printf("Memory allocation failed for queue_1.\n");
        return 1;
    }
    queue_2 = (int *)malloc(stack_size * sizeof(int));
    if (!queue_2) {
        printf("Memory allocation failed for queue_2.\n");
        free(queue_1);
        return 1;
    }
    while (1) {
        printf("Stack Operations using array:\n");
        printf("1. Push to Stack.\n");
        printf("2. Pop in Stack.\n");
        printf("3. Peek in Stack.\n");
        printf("4. Check Empty Stack.\n");
        printf("5. Display and size of Stack.\n");
        printf("6. Exit program.\n");
        printf("Enter a Choice.\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter the data want to be inserted in stack:\n");
                scanf("%d", &data_value);
                push_to_stack(data_value);
                break;

            case 2:
                pop_in_stack();
                break;

            case 3:
                peek_in_stack();
                break;

            case 4:
                is_empty();
                break;

            case 5:
                size_of_stack();
                break;

            case 6:
                free(queue_1);
                free(queue_2);
                printf("Program Exited.\n");
                return 0;

            default:
                printf("Invalid Choice..!\n");
        }
    }
    return 0;
}


int main(){ 
    int queue_size, choice, front = -1, rear = -1;
    printf("Enter Queue Size: \n");
    scanf("%d", &queue_size);
    int *queue = (int *)malloc(queue_size * sizeof(int));
    if(!queue){
        return 1;
    }
    Passenger *passenger = (Passenger *)malloc(sizeof(Passenger));
    if(!passenger){
        free(queue);
        return 1;
    }
    
    while(1){
        printf("Enter your choice (1 to enqueue, 2 to dequeue, 3 to exit): \n");
        scanf("%d", &choice);
        switch(choice){
            case 1: 
                printf("Enter passenger ID: \n");
                scanf("%d", &passenger->passenger_id);
                printf("Enter passenger type (0 for VIP, 1 for SENIOR_CITIZEN, 2 for GENERAL): \n");
                scanf("%d", &passenger->passenger_type);
                printf("Enter passenger name: \n");
                scanf("%s", passenger->name);
                enqueue(passenger->passenger_id, &rear, &front, queue, queue_size);
                break;
            case 2:
                dequeue(&rear, &front, queue);
                break;
            case 3:
                free(queue);
                free(passenger);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}