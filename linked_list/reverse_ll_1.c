#include<stdio.h>
#include<stdlib.h>

struct node{
    int data_value;
    struct node *next;
};

struct node *head = NULL;

void create_node(int value){
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data_value=value;
    new_node->next =NULL;
    if(!head){
        head =new_node;
    } else{
        struct node *temporary = head;
        while(temporary->next != NULL){
            temporary = temporary->next;
        }
        temporary->next = new_node;
    }
}

void remove_kth_element(int kth_position){
    if(!head){
        return;
    }
    struct node *temporary=head;
    struct node *previous = NULL;
    int position=1;
    while(temporary != NULL){
        if(position % kth_position == 0){
            struct node *next_node = temporary;
            if(previous != NULL){
                previous->next =temporary->next;
            }else{
                head = temporary->next;
            }
            temporary = temporary->next;
            free(next_node);
        }else{
            previous =temporary;
            temporary = temporary->next;
        }
        position++;
    }
}

void display(){
    struct node *temporary =head;
    while(temporary != NULL){
        printf("%d ",temporary->data_value);
        temporary = temporary->next;
    }
    printf("\n");
}

int main(){
    char *input_list = (char *)malloc(1024 *sizeof(char));
    int kth_node;
    if(!input_list){
        return 1;
    }
    scanf("%[^\n]s",input_list);
    int index=0;
    while(input_list[index] != '\0'){
        if((input_list[index]>='0' && input_list[index]<='9') || input_list[index] == '-'){
            int number =0;
            int is_negative =1;
            if(input_list[index] == '-'){
                is_negative = -1;
                index++;
            }
            while(input_list[index] >='0' && input_list[index]<='9'){
                number = number * 10 + (input_list[index]-'0');
                index++;
            }
            create_node(number * is_negative);
            number=0;
        }
        else{
            index++;
        }
    }
    scanf("%d",&kth_node);
    remove_kth_element(kth_node);
    display();
    free(input_list);
    return 0;
}