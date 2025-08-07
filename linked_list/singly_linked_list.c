#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};

struct node *head = NULL;
struct node *temp=NULL;

struct node *create_new_node(int value){
    struct node *temp = (struct node*)malloc(sizeof(struct node));
    temp->data =value ;
    temp->next = NULL;
    return temp;
}

void traverse_list(){
    temp =head;
    if(!head){
        printf("No elements present.!\n");
        return;
    }
    while(temp != NULL){
        printf("%d ",&temp->data);
        temp=temp->next;
    }
    printf("\n");
}

void insert_at_begin(int value){
    struct node *newnode = create_new_node(value);
    newnode->next = head;
    head=newnode;
}

void insert_at_end(int value){
    struct node *newnode = create_new_node(value);
    if(!head){
        head =newnode;
    } else{
        struct node *temp =head;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next =newnode;
    }
}

void insert_at_specific(int value,int position){
    int count=0,index=1;
    temp=head;
    struct node *newnode=create_new_node(value);
    while(temp != NULL){
        temp=temp->next;
        count++;
    }
    temp=head;
    if(position>count){
        printf("Invalid Position.\n");
        return;
    }
    else if(position == 0){
        newnode->next = head;
        head=newnode;
    }
    else{
        while(index < position){
            temp  = temp->next;
            index++;
        }
        newnode->next = temp->next;
        temp->next=newnode;
    }
    printf("Element Inserted at Specific Position.\n");
}

void delete_from_first(){
    if(!head){
        printf("No elements Present.");
        return;
    }
    temp = head;
    head = head->next;
    free(temp);
    printf("Node deleted successfully from begining.");
}

void delete_from_end(){
    if(!head){
        printf("No elements Present.");
        return;
    }
    temp =head;
    while(temp->next->next != NULL){
        temp = temp->next;
    }
    free(temp->next);
    temp->next = NULL;
    printf("Node deleted successfully from end.");
}

void delete_from_specific(int position){
    if(!head){
        printf("No elements Present.");
        return;
    }
    int count=0,index=1;
    temp=head;
    struct node *next_node=NULL;
    while(temp != NULL){
        temp=temp->next;
        count++;
    }
    temp=head;
    if(position>count){
        printf("Invalid Position.\n");
        return;
    }
    else if(position == 0){
         head = head->next;
         free(temp);
    }
    else{
        while(index < position -1){
            temp  = temp->next;
            index++;
        }
        next_node = temp->next;
        temp->next = next_node->next;
        free(next_node);
    }
    printf("Node deleted successfully from given position.");
}

void update_element(int position, int value){
    if(!head){
        printf("No elements present.");
        return;
    }
    int count=0,index=1;
    temp=head;
    struct node *next_node=NULL;
    while(temp != NULL){
        temp=temp->next;
        count++;
    }
    temp=head;
    if(position>count){
        printf("Invalid Position.\n");
        return;
    }
    while(index < position){
        temp  = temp->next;
        index++;
    }
    temp->data = value;
    printf("Node Updated.");
}

int main(){
    int choice,data,position;
    while(1){
        printf("Linked List operations:\n");
        printf("1.Get new node:\n");
        printf("2.Traverse all.\n");
        printf("3.Insert at begin.\n");
        printf("4.Insert at end.\n");
        printf("5.Insert at specific position.\n");
        printf("6.Delete at begin.\n");
        printf("7.Delete at end.\n");
        printf("8.Delete at specific position.\n");
        printf("9.Update Element.\n");
        printf("Enter your choice:\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            printf("Enter the data you want to insert:\n");
            scanf("%d",&data);
            struct node *newnode= create_new_node(data);
            if(head == NULL){
                head=temp=newnode;
            }
            else{
                temp->next=newnode;
                temp =newnode;
            }
            printf("Node Inserted Successfully.\n");
            break;
            
            case 2:
            printf("Linked List is:\n");
            traverse_list();
            break;

            case 3:
            printf("Enter data you want to insert at begin:\n");
            scanf("%d",&data);
            insert_at_begin(data);
            printf("Node Inserted Successfully.\n");
            break;

            case 4:
            printf("Enter data you want to insert at end:\n");
            scanf("%d",&data);
            insert_at_end(data);
            printf("Data Inserted at End.\n");
            break;
            
            case 5:
            printf("Enter data you want to insert at specific position:\n");
            scanf("%d",&data);
            printf("Enter position where you want to insert:\n");
            scanf("%d",&position);
            insert_at_specific(data,position);
            break;

            case 6:
            delete_from_first();
            break;

            case 7:
            delete_from_end();
            break;

            case 8:
            printf("Enter position where you want to delete:\n");
            scanf("%d",&position);
            delete_from_specific(position); 
            break;           

            case 9:
            printf("Enter position where you want to update:\n");
            scanf("%d",&position);
            printf("Enter new data value:\n");
            scanf("%d",&data);
            update_element(position,data);
            break;

            default:
            printf("Invalid Choice.\n");
        }
    }
    return 0;
}