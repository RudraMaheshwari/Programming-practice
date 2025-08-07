#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct node{
    int data;
    struct node *next;
} Node;

Node *createList(char *str){
    Node *head = NULL;
    Node *temp = NULL;
    Node *p = NULL;
    for(int i = 0; str[i] != '\0'; i++){
        if(str[i] == ' ') { continue; }
        temp = (Node*)malloc(sizeof(Node));
        temp->data = str[i] - '0';
        temp->next = NULL;
        if(head == NULL){
            head = temp;
            p = temp;
        }
        else{
            p->next = temp;
            p = p->next;
        }
    }
    return head;
}

void printList(Node *head){
    Node *current = head;
    while(current != NULL){
        printf("%d->", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

Node *addtwoList(Node *head, Node *head2){
    Node *dummy = (Node*)malloc(sizeof(Node));
    dummy->data = 0;
    dummy->next = NULL;
    Node *temp = dummy;
    int carry = 0;
    while(head != NULL || head2 != NULL){
        int sum = 0;
        if(head != NULL){
            sum += head->data;
            head = head->next;
        }
        if(head2 != NULL){
            sum += head2->data;
            head2 = head2->next;
        }
        sum += carry;
        carry = sum / 10;
        Node *newNode = (Node*)malloc(sizeof(Node));
        newNode->data = sum % 10;
        newNode->next = NULL;
        temp->next = newNode;
        temp = temp->next;
    }
    if(carry){
        Node *newNode = (Node*)malloc(sizeof(Node));
        newNode->data = carry;
        newNode->next = NULL;
        temp->next = newNode;
    }
    return dummy->next;
}

int main(){
    char str[100];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    Node *head = createList(str);
    printList(head);

    char str2[100];
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';

    Node *head2 = createList(str2);
    printList(head2);

    Node *head3 = addtwoList(head, head2);
    printList(head3);

    return 0;
}