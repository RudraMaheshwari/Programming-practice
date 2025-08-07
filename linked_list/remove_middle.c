#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

struct node{
    int data_value;
    struct node *next;
};

struct node *head = NULL;

void create_node(int value){
    struct node *new_node =(struct node *)malloc(sizeof(struct node));
    new_node->data_value = value;
    new_node->next = NULL;
    if(head == NULL){
        head = new_node;
    }else{
        struct node *temporary_pointer = head;
        while(temporary_pointer->next != NULL){
            temporary_pointer = temporary_pointer->next;
        }
        temporary_pointer->next = new_node;
    }
}

int count_nodes(){
    int count =0;
    struct node *temporary_pointer = head;
    while(temporary_pointer != NULL){
        temporary_pointer = temporary_pointer->next;
        count++;
    }
    return count;
}

void remove_middle_element(){
    int count= count_nodes();
    if(count == 0){
        return;
    }else if(count ==1){
        free(head);
        head =NULL;
        return;
    }else {
        struct node *temporary_pointer = head;
        struct node *next_node =NULL;
        int middle = (count/2);
        for(int index=0;index < middle-1;index++){
            temporary_pointer = temporary_pointer->next;
        }
        next_node= temporary_pointer->next;
        temporary_pointer->next = next_node->next;
        free(next_node);
    }
}

void display_list(){
    if(!head){
        return;
    }
    struct node *temporary_pointer = head;
    while(temporary_pointer != NULL){
        printf("%d ",temporary_pointer->data_value);
        temporary_pointer=temporary_pointer->next;
    }
    printf("\n");
}

int main() {
    int data_value;
    while(scanf("%d",&data_value) != EOF){
        create_node(data_value);
    }
    remove_middle_element();
    display_list();
    return 0;
}
