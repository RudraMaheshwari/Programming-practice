#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define TABLE_SIZE 10

typedef struct node{
    char key;
    int value;
    struct node *next;
}Node;

Node *hash_table[TABLE_SIZE];

int hash(char key){
    return key % TABLE_SIZE;
}

void insert_value(char key, int value){
    int index = hash(key);
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->key = key;
    new_node->value = value;
    new_node->next = NULL;
    if(hash_table[index] == NULL){
        hash_table[index] = new_node;
    } else{
        Node *temp = hash_table[index];
        while(temp != NULL){
            if(temp->key == key){
                temp->value = value;
                return;
            }
            temp = temp->next;
        }
        new_node->next = hash_table[index];
        hash_table[index] = new_node;
    }
}

int search_val(char key){
    int index = hash(key);
    Node *temp = hash_table[index];
    while(temp != NULL){
        if(temp->key == key){
            return temp->value;
        }
        temp = temp->next;
    }
    return -1;
}

void delete_key(char key){
    int index = hash(key);
    Node *temp = hash_table[index];
    Node *prev = NULL;
    while(temp != NULL){
        if(temp->key == key){
            if(prev == NULL){
                hash_table[index] = temp->next;
            } else{
                prev->next = temp->next;
            }
            printf("Key %c deleted\n",key);
            return;
        }
        prev = temp;
        temp = temp->next;
        printf("Key not present.\n");
    }
}

void display(){
    for(int i = 0; i < TABLE_SIZE; i++){
        Node *temp = hash_table[i];
        if(temp != NULL){
            printf("Index: %d\n", i);
            while(temp != NULL){
                printf("(%c, %d)", temp->key, temp->value);
                if(temp->next != NULL){
                    printf(" ");
                }
                temp = temp->next;
            } 
            printf("\n");
        }
    }
}


int main(){
    int choice,no_of_op,value;
    char key;
    scanf("%d",&no_of_op);
    getchar();
    while(no_of_op){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            getchar();
            printf("Enter Key:\n");
            scanf("%c",&key);
            getchar();
            printf("Enter Value:\n");
            scanf("%d",&value);
            insert_value(key,value);
            break;

            case 2:
            printf("Enter Key:\n");
            scanf("%c",&key);
            getchar();
            delete_key(key);
            break;

            case 3:
            printf("Enter Key:\n");
            scanf("%c",&key);
            getchar();
            int result = search_val(key);
            if(result == -1){
                printf("No key Exist.\n");
            } else{
                printf("value at key %d is: %d\n",key,result);
            }
            break;

            case 4:
            display();
            break;
        }
        no_of_op--;
    }
    return 0;
}