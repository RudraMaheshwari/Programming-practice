#include<stdio.h>
#include<stdlib.h>

struct node{
    int data_value;
    struct node *next;
};

struct node *head_pointer=NULL;

void create_node(int data_value){
    struct node *new_node =(struct node *)malloc(sizeof(struct node));
    new_node->data_value = data_value;
    new_node->next=NULL;
    if(head_pointer == NULL){
        head_pointer=new_node;
    }
    else{
        struct node *temporary_pointer =head_pointer;
        while(temporary_pointer->next != NULL){
            temporary_pointer = temporary_pointer->next;
        }
        temporary_pointer->next=new_node;
    }
}

void remove_kth_element(int kth_node){
    if(!head_pointer){
        return;
    }
    struct node *temporary_pointer = head_pointer;
    struct node *previous_pointer = NULL;
    int position =1;
    while(temporary_pointer!=NULL){
        if(position %kth_node == 0){
            struct node *next_node = temporary_pointer;
            if(previous_pointer != NULL){
                previous_pointer->next = temporary_pointer->next;
            }
            else{
                head_pointer = temporary_pointer->next;
            }
            temporary_pointer = temporary_pointer->next;
            free(next_node);
        } else{
            previous_pointer= temporary_pointer;
            temporary_pointer=temporary_pointer->next;
        }
        position++;
    }
}

void display(){
    if(!head_pointer){
        return;
    }
    struct node *temporary_pointer=head_pointer;
    while(temporary_pointer != NULL){
        printf("%d ",&temporary_pointer->data_value);
        temporary_pointer=temporary_pointer->next;        
    }
}

int main(){
    int value, kth_node;
    char ch;
    while(scanf("%d",&value)==1){
        create_node(value);
        if((ch = getchar())=='\n'){
            break;
        }
    }
    scanf("%d",&kth_node);
    remove_kth_element(kth_node);
    display();
    return 0;
}