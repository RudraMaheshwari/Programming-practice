#include<stdio.h>
#include<stdlib.h>
#include<string.h>

enum severity_level {
    CRITICAL,
    SERIOUS,
    STABLE,
    NONE
};

typedef struct node{
    int data;
    enum severity_level level;
    struct node *next;
} Node;

enum severity_level check(char *severity_level){
    if(strcmp(severity_level,"CRITICAL")== 0){
        return CRITICAL;
    } else if(strcmp(severity_level,"SERIOUS")==0){
        return SERIOUS;
    } else if(strcmp(severity_level,"STABLE")==0){
        return STABLE;
    } else{
        return NONE;
    }
}

char *convert_string(enum severity_level level){
    if(level == CRITICAL){
        return "CRITICAL";
    } else if(level == SERIOUS){
        return "SERIOUS";
    } else if(level == STABLE){
        return "STABLE";
    } else{
        return NULL;
    }
}

Node *create_node(int value,char *severity_level){
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = value;
    new_node->level = check(severity_level);
    new_node->next = NULL;
    return new_node;
}

void display(Node *head){
    Node *temp = head;
    while(temp != NULL){
        printf("%d, %s\n",temp->data,convert_string(temp->level));
        temp = temp->next;
    }
    printf("\n");
}

Node *merge(Node *left, Node *right){
    if(left == NULL){
        return right;
    }
    if(right == NULL){
        return left;
    }
    Node *dummy = create_node(-1,"NONE");
    Node *temp = dummy;
    while(left != NULL && right != NULL){
        if(left->level < right->level || (left->level == right->level && left->data <= right->data)){
            // if(left->data <= right->data){
                temp->next = left;
                left = left->next;
            // }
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
    while(fast->next!= NULL && fast->next->next != NULL){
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
    mid->next =NULL;
    left = merge_sort(left);
    right = merge_sort(right);
    Node *result = merge(left,right);
    return result;
}

int main(){
    Node *head = NULL;
    int array_size;
    printf("Enter No of Patients:\n") ;
    scanf("%d",&array_size);
    int *array = (int *)malloc(sizeof(int) * array_size);
    if(!array){
        return 1;
    }   
    for(int i=0;i<array_size;i++){
        char *level= (char *)malloc(20 * sizeof(char));
        if(!level){
            free(array);
            return 1;
        }
        scanf("%d %s",&array[i],level);
        Node *new_node = create_node(array[i],level);
        if(!head){
            head = new_node;
        } else{
            Node *temp = head;
            while(temp ->next != NULL){
                temp = temp->next;
            }
            temp->next = new_node;
        }
        free(level);
    }
    printf("\n");
    display(head);
    Node *ll = merge_sort(head);
    printf("\n");
    display(ll);
    free(array);
    return 0;
}