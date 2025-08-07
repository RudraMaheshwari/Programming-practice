#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

struct node{
    int data_value;
    struct node *next;
};

struct node *head=NULL;

void creating_node(int value){
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data_value = value;
    new_node->next =NULL;
    if(head == NULL){
        head = new_node;
    }else {
        struct node *temporary_pointer = head;
        while(temporary_pointer->next != NULL){
            temporary_pointer=temporary_pointer->next;
        }    
        temporary_pointer->next = new_node;
    }
}

void display_list(){
    if(!head){
        return;
    }
    struct node *temporary_pointer = head;
    while(temporary_pointer != NULL){
        printf("%d ",&temporary_pointer->data_value);
        temporary_pointer=temporary_pointer->next;
    }
    printf("\n");
}

void reverse_list(){
    struct node *previous_node, *current_node, *next_node;
    previous_node=NULL;
    current_node = next_node = head;
    while(next_node != NULL){
        next_node = current_node->next;
        current_node->next = previous_node;
        previous_node = current_node;
        current_node = next_node;
    }
    head = previous_node;
}

int main() {
    int data_value;
    while(scanf("%d",&data_value)==1){
     creating_node(data_value);   
    }
    reverse_list();
    display_list();
    return 0;
}
