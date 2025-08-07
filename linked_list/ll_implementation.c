#include<stdio.h>
#include<stdlib.h>

struct node{
    int data_value;
    struct node *next;
};

struct node *head=NULL;
struct node *temporary = NULL;

struct node *create_node(int value){
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data_value = value;
    new_node->next =NULL;
    return new_node;
}

void insert_at_begin(int value){
    struct node *newnode=create_node(value);
    if(!head){
        head =newnode;
    }
    else{
        newnode->next = head;
        head = newnode;
    }
}

void display(){
    temporary = head;
    while(temporary != NULL){
        printf("%d ",temporary->data_value);
        temporary =temporary->next;
    }    
    printf("\n");
}

int count_node(){
    int count =0;
    temporary =head;
    while(temporary != NULL){
        temporary = temporary->next;
        count++;
    }
    return count;
}

void insert_at_end(int value){
    struct node * new_node = create_node(value);
    if(!head){
        head = new_node;
    }
    else{
        temporary = head;
        while(temporary->next != NULL){
            temporary = temporary->next;
        }
        temporary->next = new_node;
        new_node->next = NULL;
    }

}

void insert_at_specific(int value, int position){
    int count = count_node(),index =1;
    struct node *newnode = create_node(value);
    temporary = head;
    if(position>count+1 || position<=0){
        printf("invalid position.\ns");
        return;
    }
    else if(position == 1){
        newnode->next = head;
        head = newnode;
    }else{
        while(index<position-1){
            temporary = temporary->next;
            index++;
        }
        newnode->next = temporary->next;
        temporary->next = newnode;
    }
}

void delete_at_begin(){
    if(!head){
        return;
    }else{
        temporary = head;
        head = head->next;
        free(temporary);
    }
}


void delete_at_end(){
    if(!head){
        return;
    }
    else{
        temporary = head;
        while(temporary->next->next != NULL){
            temporary = temporary->next;
        }
        free(temporary->next);
        temporary->next=NULL;
    }
}

void delete_at_specific(int position){
    int count= count_node(),index=1;
    struct node *next_node = NULL;
    if(!head){
        return;
    }
    temporary = head;
    if(position > count || position<=0){
        printf("invalid.\n");
        return;
    } else if(position == 1){
        head = head->next;
        free(temporary);
    } else{
        while(index<position-1){
            temporary = temporary->next;
            index++;
        }
        next_node = temporary->next;
        temporary->next = next_node->next;
        free(next_node);
    }
}

void update_specific(int value,int position){
    int index=1,count = count_node();
    if(!head){
        return;
    }
    struct node *next_node= NULL;
    temporary = head;
    if(position>count || position <= 0){
        printf("Invalid.\n");
        return;
    }else if(position == 1){
        head->data_value= value;
    } else{
        while(index<position){
            temporary = temporary->next;
            index++;
        }
        temporary->data_value = value;
    }
}

int main(){
    int choice,data,position;
    while(1){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            display();
            break;

            case 2:
            printf("Enter data you want to insert:\n");
            scanf("%d",&data);
            insert_at_begin(data);
            break;

            case 3:
            printf("Enter data you want to insert:\n");
            scanf("%d",&data);
            insert_at_end(data);
            break;

            case 4:
            printf("Enter position:\n");
            scanf("%d",&position);
            printf("Enter data you want to insert:\n");
            scanf("%d",&data);
            insert_at_specific(data,position);
            break;

            case 5:
            delete_at_begin();
            break;

            case 6:
            delete_at_end();
            break;

            case 7:
            printf("Enter position:\n");
            scanf("%d",&position);
            delete_at_specific(position);
            break;

            case 8:
            printf("Enter position:\n");
            scanf("%d",&position);
            printf("Enter data you want to insert:\n");
            scanf("%d",&data);
            update_specific(data,position);
            break;

            default:
            printf("Invalid Choice.\n");
            break;
        }
    }
}