#include<stdio.h>
#include<stdlib.h>
#include<stdio.h>

typedef struct Node{
    int number;
    struct Node* next;
} Node;

typedef struct{
    Node *head;
} hash_map;

Node *create_node(int number){
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->number = number;
    new_node->next = NULL;
    return new_node;
}

void insert_in_map(hash_map *map,int remainder,int number){
    Node *new_node = create_node(number);
    new_node->next = map[remainder].head;
    map[remainder].head = new_node;
}

void find_pair(hash_map* map, int value, int number){
    Node* temp = map[value].head;
    while(temp){
        printf("%d %d\n", number, temp->number);
        temp = temp->next;
    }
}

int main(){
    int array_size;
    scanf("%d",&array_size);
    int k;
    scanf("%d",&k);
    int *input_array=(int *)malloc(array_size * sizeof(int));
    if(!input_array){
        return 1;
    }
    for(int i=0;i<array_size;i++){
        scanf("%d",&input_array[i]);
    }
    hash_map *map=(hash_map *)calloc(k, sizeof(hash_map));
    if(!map){
        free(input_array);
        return 1;
    }
    for(int i=0;i<array_size;i++){
        int number =input_array[i];
        int remainder = number % k;
        int value = (k-remainder) %k;
        find_pair(map,value,number);
        insert_in_map(map,remainder,number);
    }
    for(int i =0;i<k;i++){
        Node *temp = map[i].head;
        while(temp){
            Node *current = temp;
            temp = temp->next;
            free(current);
        }
    }
    free(input_array);
    free(map);
    return 0;
}