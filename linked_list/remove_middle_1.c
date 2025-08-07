#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
 
typedef struct node{
    int value;
    struct node* next;
}Node;
 
Node *createList(char *input){
    Node *head = NULL;
    Node *current = NULL;
    char *token = strtok(input," ");
    while(token != NULL){
        Node *newNode = (Node*)malloc(sizeof(Node));
        newNode->value = atoi(token);
        newNode->next = NULL;
        if(head == NULL){
            head = newNode;
            current = newNode;
        }
        else{
            current->next = newNode;
            current = current->next;
        }
        token = strtok(NULL," ");
    }
    return head;
}
 
Node *removeMiddle(Node *head) {
   if (head == NULL || head->next == NULL) {
       return NULL;
   }
   Node *slow = head;
   Node *fast = head;
   int count = 0;
   while (fast != NULL && fast->next != NULL) {
       fast = fast->next->next;
       count++;
   }
   if (count == 0) {
       Node *temp = head->next;
       free(head);
       return temp;
   }
   Node *current = head;
   for (int i = 1; i < count; i++) {
       current = current->next;
   }
   Node *middleNode = current->next;
   current->next = middleNode->next;
   free(middleNode);
   return head;
}
 
void printLinkedList(Node *head){
    Node *current = head;
    while(current){
        printf("%d ",current->value);
        current = current->next;
}
    printf("\n");
}
 
int main() {
    char input[1000];
    fgets(input,sizeof(input),stdin);
    Node *head = createList(input);
       
    removeMiddle(head);
    printLinkedList(head);
   
 
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */    
    return 0;
}