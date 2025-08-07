#include<stdio.h>
#include<stdlib.h>

struct node {
    int data_value;
    struct node *next;
};

struct node *head = NULL;

void create_node(int value){
    struct node *new_node= (struct node*)malloc(sizeof(struct node));
    new_node->data_value =value;
    new_node->next = NULL;
    if(!head){
        head =new_node;
    } else {
        struct node *temporary = head;
        while(temporary->next != NULL){
            temporary = temporary->next;
        }
        temporary->next = new_node;
    }
}

void delete_specific_data(int deleting_data){
    if(!head){
        return;
    }
    struct node *temporary = head;
    struct node *previous = NULL;
    while(temporary != NULL){
        if(temporary->data_value == deleting_data){
            if(previous == NULL){
                head = temporary->next;
                free(temporary);
                temporary=previous->next;
            } else{
                previous->next = temporary->next;
                free(temporary);
                temporary = previous->next;
            }
        }else{
            previous = temporary;
            temporary = temporary->next;
        }
    }
}

void display(){
    struct node *temporary = head;
    while(temporary != NULL){
        printf("%d ",temporary->data_value);
        temporary = temporary->next;
    }
    printf("\n");
}


int main(){
    int deleting_data;
    char *input_list = (char *)malloc(100000 * sizeof(char));
    if(!input_list){
        return 1;
    }
    scanf("%[^\n]s",input_list);
    getchar();
    int index=0;
    while(input_list[index] != '\0'){
        if((input_list[index] >='0' && input_list[index] <= '9') || input_list[index] == '-'){
            int number =0,is_negative=1;
            if(input_list[index] == '-'){
                is_negative =-1;
                index++;
            }
            while(input_list[index] >='0' && input_list[index] <= '9'){
                number = number *10 +(input_list[index]-'0');
                index++;
            }
            create_node(number *is_negative);
            number =0;
        }else{
            index++;
        }
    }
    scanf("%d",&deleting_data);
    delete_specific_data(deleting_data);
    display();
    free(input_list);
    return 0;
}