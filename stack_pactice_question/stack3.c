#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct node{
    char task[100];
    struct node *next;
}Node;

Node * create_node(char task[100]){
    Node *new_task = (Node *)malloc(sizeof(Node));
    strcpy(new_task->task,task);
    new_task->next = NULL;
    return new_task;
}

void add_task(Node **head){
    char task[100];
    printf("Enter new Task:\n");
    scanf("%s",task);
    getchar();
    Node *new_task = create_node(task);
    if(*head == NULL){
        *head = new_task;
    } else{
        Node *temp = *head;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = new_task;
    }
}

void complete_task(Node **head){
    if(*head == NULL){
        return;
    }
    Node *temp = *head;
    while(temp->next->next != NULL){
        temp = temp->next;
    }
    printf("Deleted Task: %s\n",temp->next->task);
    free(temp->next);
    temp->next = NULL;
}

void display(Node *head){
    Node *temp = head;
    printf("Pending Task:\n");
    while(temp != NULL){
        printf("Task: %s\n",temp->task);
        temp = temp->next;
    }
}

int main(){
    Node *head = NULL;
    int choice,no_of_op;
    scanf("%d",&no_of_op);
    while(no_of_op){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            add_task(&head);
            break;

            case 2:
            complete_task(&head);
            break;

            case 3:
            display(head);
            break;
        }
        no_of_op--;
    }
    return 0;
}