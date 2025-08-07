#include<stdio.h>
#include<stdlib.h>
#include<string.h>

enum grade{
    A,B,C,D,E,F
};

typedef struct node{
    char name[50];
    enum grade grade;
    struct node *next;
} Node;

enum grade grade_check(char ch){
    if(ch == 'A'){
        return A;
    } else if(ch == 'B'){
        return B;
    }else if(ch == 'C'){
        return C;
    }else if(ch == 'D'){
        return D;
    }else if(ch == 'E'){
        return E;
    }else if(ch == 'F'){
        return F;
    } else{
        return -1;
    }
}

char convert_char(enum grade ch){
    if(ch == A){
        return 'A';
    } else if(ch == B){
        return 'B';
    }else if(ch == C){
        return 'C';
    }else if(ch == D){
        return 'D';
    }else if(ch == E){
        return 'E';
    }else if(ch == F){
        return 'F';
    } else{
        return ' ';
    }
}

Node *create_node(char *name,char grade){
    Node *new_node = (Node *)malloc(sizeof(Node));
    strcpy(new_node->name, name);
    new_node->grade = grade_check(grade);
    new_node->next = NULL;
    return new_node;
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

Node *merge(Node *left, Node *right){
    if(left == NULL){
        return right;
    }
    if(right == NULL){
        return left;
    }
    Node *dummy = (Node *)malloc(sizeof(Node));
    Node *temp = dummy;
    while(left != NULL && right != NULL){
        if(left->grade < right->grade){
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

Node *merge_sort(Node *head){
    if(head == NULL || head->next == NULL){
        return head;
    }
    Node *mid = find_mid(head);
    Node *left = head;
    Node *right = mid->next;
    mid->next = NULL;
    left = merge_sort(left);
    right = merge_sort(right);
    Node *result = merge(left,right);
    return result;
}

void insert_node(Node **head){
    char *name = (char *)malloc(50* sizeof(char));
    char grade;
    getchar();
    scanf("%[^\n]s",name);
    getchar();
    scanf("%c",&grade);
    getchar();
    Node *new_node = create_node(name,grade);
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

void display(Node **head){
    Node *temp = *head;
    while(temp != NULL){
        printf("%s - %c\n",temp->name,convert_char(temp->grade));
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    Node *head = NULL;
    int choice, no_of_op;
    scanf("%d",&no_of_op);
    while(no_of_op){
        printf("ENter choice:\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
            insert_node(&head);
            break;
            case 2:
            display(&head);
            break;
            case 3:
            return 1;
            break;
            default:
            printf("Invalid Choice.\n");
            break;
        }
        no_of_op--;
    }
    return 0;
}