#include<stdio.h>
#include<stdlib.h>

struct node{
    int data;
    struct node *next;
};

// struct node *head=NULL;
// struct node *temp = NULL;

struct node *create_node(int value){
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

void display(struct node *head){
    struct node *temp = head;
    while(temp != NULL){
        printf("%d ",temp->data);
        temp = temp->next;
    }
    printf("\n");
}

struct node *create_node_with_string(char *input_string){
    struct node *head=NULL;
    struct node *temp = NULL;
    int i=0;
    while(input_string[i] != '\0'){
        if((input_string[i]>='0' && input_string[i] <='9') || input_string[i] == '-'){
            int number =0,is_negative =1;
            if(input_string[i] == '-'){
                is_negative = -1;
                i++;
            }
            while(input_string[i]>='0' && input_string[i] <='9'){
                number = number *10 + (input_string[i]-'0');
                i++;
            }
            struct node* new_node=create_node(number * is_negative);
            if(head == NULL){
                head = temp=new_node;
            }else{
                temp->next = new_node;
                temp= temp->next;
            }
        }
        else{
            i++;
        }
    }
    return head;
}

struct node* add_two_number(struct node *l1,struct node *l2){
    struct node *l3 = create_node(0);
    struct node *dummy= l3;
    int carry =0;
    while(l1 && l2){
        int value = l1->data + l2->data + carry;
        carry = value/10;
        l3->next = create_node(value % 10);
        l3 = l3->next;
        l2 = l2->next;
        l1 = l1->next;
    }
    while(l1){
        int value = l1->data + carry;
        carry = value/10;
        l3->next = create_node(value % 10);
        l3 = l3->next;
        l1 = l1->next;
    }
    while(l2){
        int value = l2->data + carry;
        carry = value/10;
        l3->next = create_node(value % 10);
        l3 = l3->next;
        l2 = l2->next;
    }
    if(carry){
        l3->next = create_node(carry);
    }
    return dummy->next;
}

int main(){
    char *input_1 = (char *)malloc(1024 * sizeof(char));
    if(!input_1){
        return 1;
    }
    scanf("%[^\n]s",input_1);
    getchar();
    char *input_2 = (char *)malloc(1024 * sizeof(char));
    if(!input_2){
        free(input_1);
        return 1;
    }
    scanf("%[^\n]s",input_2);
    getchar();

    struct node * l1= create_node_with_string(input_1);
    display(l1);
    struct node * l2= create_node_with_string(input_2);

    struct node *result=add_two_number(l1,l2);

    display(result);
    free(input_1);
    free(input_2);
    return 0;
}