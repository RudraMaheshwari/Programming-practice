#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct thread_node {
    char name[10];
    int priority;
    struct thread_node *next;
};
typedef struct thread_node thread_node;

struct priority_queue {
    thread_node *front, *rear;
};
typedef struct priority_queue priority_queue;

void enqueue(priority_queue *queue, thread_node *thread) {
    thread_node* new_node = (thread_node *)malloc(sizeof(thread_node)); 
    if (new_node == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    // Copy thread data
    strcpy(new_node->name, thread->name);
    new_node->priority = thread->priority;
    new_node->next = NULL;

    if (queue->front == NULL && queue->rear == NULL) {
        // If the queue is empty
        queue->front = queue->rear = new_node;
    } else {
        // Insert in order based on priority
        thread_node *temp = queue->front;
        thread_node *prev = NULL;

        // Find the right position based on priority (higher priority first)
        while (temp != NULL && temp->priority >= new_node->priority) {
            prev = temp;
            temp = temp->next;
        }

        if (prev == NULL) {
            // Insert at the beginning
            new_node->next = queue->front;
            queue->front = new_node;
        } else {
            // Insert after the prev node
            prev->next = new_node;
            new_node->next = temp;
        }
    }
}

thread_node* dequeue(priority_queue *queue) {
    if (queue->front == NULL) {
        return NULL; // Queue is empty
    }

    thread_node *temp = queue->front;
    queue->front = queue->front->next;

    if (queue->front == NULL) {
        queue->rear = NULL; // If the queue becomes empty
    }

    temp->next = NULL; // Remove the next pointer for the dequeued node
    return temp;
}

/*=======DO NOT MODIFY THE CODE BELOW =======*/

thread_node* create_node(char *thread_name, int thread_priority) {
    thread_node *thread;
    thread = malloc(sizeof(thread_node));
    thread->priority = thread_priority;
    strcpy(thread->name, thread_name);
    thread->next = NULL;

    return thread;
}

// Get new queue
priority_queue* create_queue() {
    priority_queue *queue = malloc(sizeof(priority_queue));
    queue->front = NULL;
    queue->rear = NULL;

    return queue;
}

void display(thread_node *thread) {
    printf("%s %d\n", thread->name, thread->priority);
}

int main(int argc, char * argv[]) {
    int thread_count, thread_priority;
    char thread_name[10];

    priority_queue *queue = create_queue();

    scanf("%d", &thread_count);

    thread_node *thread[thread_count];

    // Input the Thread priority table and put it in the queue.
    for (int index = 0; index < thread_count; index++) {
        scanf("%s %d", thread_name, &thread_priority);

        thread[index] = create_node(thread_name, thread_priority);

        enqueue(queue, thread[index]);
    }

    // Dequeue and display the threads
    for (int index = 0; index < thread_count; index++) {
        // Dequeue will return threads
        thread_node* t = dequeue(queue);
        if (t != NULL) {
            display(t);
            free(t);  // Don't forget to free the memory allocated for the dequeued node.
        }
    }

    free(queue); // Free the queue memory
    return 0;
}
