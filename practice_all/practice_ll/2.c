#include<stdio.h>
#include<stdlib.h>

struct node{
    int data;
    struct node *next;
};

struct node *head =NULL;
struct node *temp =NULL;

struct node *create_node(int value){
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

void display(){
    temp = head;
    while(temp != NULL){
        printf("%d ",temp->data);
        temp =temp->next;
    }
    printf("\n");
}

void insert_at_end(int value){
    struct node* newnode= create_node(value);
    if(!head){
        return;
    }
    temp = head;
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next=newnode ;
    newnode->next = NULL;
}

int main(){
    int value,data;
    printf("data to insert at end:\n");
    scanf("%d",&value);
    int n;
    printf("no of nodes to be created:\n");
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&data);
        struct node *new_node=create_node(data);
        if(head == NULL){
            head = new_node;
        }
        else{
            temp = head;
            while(temp->next != NULL){
                temp = temp->next;
            }
            temp->next = new_node;
        }
    }
    display();
    insert_at_end(value);
    display();
    return 0;
}