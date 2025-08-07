#include<stdio.h>
#include<stdlib.h>

struct node{
    int data_value;
    struct node *next;
}node;

struct node *head_pointer=NULL;

void create_node(int value){
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data_value = value;
    new_node->next = NULL;
    if(!head_pointer){
        head_pointer = new_node;
    }
    else{
        struct node *temporary_pointer= head_pointer;
        while(temporary_pointer->next != NULL){
            temporary_pointer = temporary_pointer->next;
        }
        temporary_pointer->next = new_node;
    }
}

void delete_specific_node(int deleting_value){
    if(!head_pointer){
        return;
    }
    struct node *temporary_pointer = head_pointer;
    struct node *previous_pointer = NULL;
    while(temporary_pointer!=NULL){
        if(temporary_pointer->data_value == deleting_value){
            if(previous_pointer == NULL){
                head_pointer = temporary_pointer->next;
                free(temporary_pointer);
                temporary_pointer=head_pointer;
            }
            else{
                previous_pointer->next = temporary_pointer->next;
                free(temporary_pointer);
                temporary_pointer =previous_pointer->next;
            }
        } else{
            previous_pointer= temporary_pointer;
            temporary_pointer=temporary_pointer->next;
        }
    }
}

void display(){
    if(!head_pointer){
        return;
    }
    struct node *temporary_pointer = head_pointer;
    while(temporary_pointer != NULL){
        printf("%d ",temporary_pointer->data_value);
        temporary_pointer = temporary_pointer->next;
    }
    printf("\n");
}

int main(){
    int value, deleting_value;
    char ch;
    while(scanf("%d",&value)==1){
        create_node(value);
        if((ch=getchar())=='\n'){
            break;
        }
    }
    scanf("%d",&deleting_value);
    delete_specific_node(deleting_value);
    display();
    return 0;
}