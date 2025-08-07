#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};

struct node *head =NULL;
struct node *temp=NULL;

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
        temp = temp->data;
    }
    printf("\n");
}

int main(){
    int value,n,data;
    printf("Enter data to be deleted:\n");
    scanf("%d",&value);
    printf("Enter the no of nodes:\n");
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&data);
        struct node *new_node = create_node(data);
        if(!head){
            head = new_node;
        }
        else{
            temp = head;
            while ((temp->next != NULL))
            {
                temp = temp->next;
            }            
            temp->next = new_node;
        }
    }
    delete_specific_node(value);
    
}