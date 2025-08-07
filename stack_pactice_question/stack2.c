#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct node{
    char item[50];
    int quantity;
    struct node *next;
} Inventory;

Inventory *create_item(char item[50],int quantity){
    Inventory *new_item = (Inventory *)malloc(sizeof(Inventory));
    strcpy(new_item->item,item);
    new_item->quantity = quantity;
    new_item->next = NULL;
    return new_item;
}

void add_item(Inventory **head){
    char item[50];
    int quantity;
    printf("Enter Item Name:\n");
    scanf("%s",item);
    printf("Enter Item Quantity:\n");
    scanf("%d",&quantity);
    Inventory *new_item = create_item(item,quantity);
    if(*head == NULL){
        *head = new_item;
        printf("Item %s with quantity %d added\n", item, quantity);
    } else{
        Inventory *temp = *head;
        while(temp->next != NULL){
            if(strcmp(item,temp->item)== 0){
                temp->quantity = temp->quantity + quantity;
                return;
            }
            temp = temp->next;
        }
        if(strcmp(item, temp->item) == 0){
            temp->quantity += quantity;
            free(new_item);
            printf("Item %s with quantity %d updated\n", item, quantity);
        } else{
            temp->next = new_item;
            printf("Item %s with quantity %d added\n", item, quantity);
        }
    }
}

void update(Inventory *head){
    char item[50];
    int new_quantity,flag =0;
    printf("Enter Item Name to update:\n");
    scanf("%s",item);
    printf("Enter Item Quantity:\n");
    scanf("%d",&new_quantity);
    if(head == NULL || head->next == NULL){
        strcpy(head->item,item);
        head->quantity = new_quantity;
    }
    Inventory *temp = head;
    while(temp != NULL){
        if(strcmp(item,temp->item)== 0){
            temp->quantity = new_quantity;
            return;
        }
        temp = temp->next;
    }
    if(!flag)
    printf("No item exist with name %s\n",item);
}

void query(Inventory *head){
    char item[50];
    int flag=0;
    printf("Enter Item Name to search:\n");
    scanf("%s",item);
    Inventory *temp = head;
    while(temp != NULL){
        if(strcmp(item,temp->item)== 0){
            printf("%d\n",temp->quantity);
            flag = 1;
            return;
        }
        temp = temp->next;
    }
    if(!flag)
    printf("No item exist with name %s\n",item);
}

int main(){
    Inventory *head = NULL;
    int choice,no_of_op;
    scanf("%d",&no_of_op);
    while(no_of_op){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            add_item(&head);
            break;

            case 2:
            update(head);
            break;

            case 3:
            query(head);
            break;

            case 4:
            return 1;
            break;

            default:
            printf("Invalid Choice..!");
            break;
        }
        no_of_op--;
    }
    return 0;
}