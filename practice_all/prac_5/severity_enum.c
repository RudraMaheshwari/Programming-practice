#include<stdio.h>
#include<stdlib.h>
#include<string.h>

enum category{
    CRITICAL,
    SERIOUS,
    STABLE,
    NONE
};

typedef struct node{
    int id;
    char name[50];
    enum category category;
    struct node *next;
} Node;

enum category enum_check(char *string){
    if(strcmp(string,"CRITICAL") == 0){
        return CRITICAL;
    } else if(strcmp(string,"SERIOUS")== 0){
        return SERIOUS;
    } else if(strcmp(string,"STABLE")==0){
        return STABLE;
    } else{
        return NONE;
    }
}

char *convert_string(enum category string){
    if(string == CRITICAL){
        return "CRITICAL";
    } else if(string == SERIOUS){
        return "SERIOUS";
    } else if(string == STABLE){
        return "STABLE";
    } else{
        return NULL;
    }
}

Node *create_node(int id,char *name,char *category){
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->id = id;
    strcpy(new_node->name,name);
    new_node->category = enum_check(category);
    new_node->next = NULL;
    return new_node;
}

Node *merge(Node *left , Node *right){
    if(left == NULL){
        return right;
    }
    if(right == NULL){
        return left;
    }
    Node *dummy = create_node(-1,"Dummy","NONE");
    Node *temp = dummy;
    while(left != NULL && right != NULL){
        if(left->category < right->category || (left->category == right->category && left->id <= right->id)){
            temp->next = left;
            left = left->next;
        } else{
            temp->next = right;
            right = right->next;
        }
        temp = temp->next;
    }
    if(left != NULL){
        temp->next = left;
    } 
    if(right != NULL){
        temp->next = right;
    }
    dummy = dummy->next;
    return dummy;
}

Node *find_mid(Node *head){
    Node *slow = head;
    Node *fast = head;
    while(fast != NULL && fast->next != NULL && fast->next->next != NULL){
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *merge_sort(Node *head){
    if(head == NULL || head->next == NULL){
        return head;
    }
    Node *mid = find_mid(head);
    Node *left = head;
    Node *right = mid->next;
    mid->next = NULL;
    left= merge_sort(left);
    right = merge_sort(right);
    Node *result= merge(left , right);
    return result;
}

void insert_node(Node **head){
    int bank_id;
    while(1){
        printf("Enter patient ID:\n");
        scanf("%d",&bank_id);
        if(bank_id<1){
            printf("Invalid ID...!");
            continue;
        }
        Node *temp = *head;
        while(temp != NULL){
            if(temp->id == bank_id){    
                printf("Invalid ID.\n");
                break;
            } else{
                temp = temp->next;
            }
        }
        if(temp == NULL){
            break;
        }
    }
    getchar();
    printf("Enter patient name:\n");
    char *name =(char *)malloc(50 * sizeof(char));
    scanf("%[^\n]s",name);
    getchar();
    printf("Enter category:\n");
    char *category = (char *)malloc(50 * sizeof(char));
    scanf("%[^\n]s",category);
    getchar();
    Node *new_node = create_node(bank_id,name,category);
    if(!(*head)){
        *head = new_node;
    } else{
        Node *temp = *head;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = new_node;
    }
    *head = merge_sort(*head);
}

void delete_node(Node **head) {
    if (!(*head)) {
        printf("Empty List.\n");
        return;
    }
    Node *temp = *head;
    *head = (*head)->next;
    temp->next = NULL;
    
    printf("Data with ID %d, Name %s, Type %s deleted.\n", temp->id,temp->name,convert_string(temp->category));
    free(temp);
}

void display_node(Node **head){
    if(!*head){
        printf("Empty List.\n");
        return;
    }
    Node *temp = *head;
    while(temp != NULL){
        printf("ID: %d, Name: %s, Category: %s\n",temp->id,temp->name,convert_string(temp->category));
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    Node *head = NULL;
    int choice,no_of_op;
    printf("Enter No of Operations:\n");
    scanf("%d",&no_of_op);
    while(no_of_op){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            insert_node(&head);
            break;
            case 2:
            delete_node(&head);
            break;
            case 3:
            display_node(&head);
            break;
            case 4:
            return 1;
            break;
            default:
            printf("Invalid choice.\n");
            break;
        }
        no_of_op--;
    }
}