#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int data;
    struct node *next;
}Node;

Node *create_node(int value){
    Node *new_node= (Node *)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}



void display(Node *head){
    Node *temp = head;
    while(temp != NULL){
        printf("%d ",temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    Node *head= NULL;
    int array_size;
    scanf("%d",&array_size);
    int *array = (int *)malloc(array_size * sizeof(int));
    if(!array){
        return 1;
    }
    for(int i =0;i<array_size;i++){
        scanf("%d",&array[i]);
        Node *new_node= create_node(array[i]);
        if(!head){
            head = new_node;
        } else{
            Node *temp = head;
            while(temp->next != NULL){
                temp = temp->next;
            }
            temp->next = new_node;
        }
    }
    display(head);
    // Node *mid = find_mid(head);
    // printf("%d",mid->data);
    Node *linked_list = merge_sort(head);
    display(linked_list);
    free(array);
    return 0;
}