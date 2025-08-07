#include<stdio.h>
#include<stdlib.h>

typedef struct node{
    int number;
    struct node *next;
}Node;

typedef struct{
    Node *head;
}hash_map;

Node *create_node(int number){
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->number = number;
    new_node->next = NULL;
    return new_node;
}

void insert_in_map(hash_map *map,int index,int number){
    Node *new_node = create_node(number);
    new_node->next = map[index].head;
    map[index].head = new_node;
}

void find_pairs(hash_map *map,int index,int number){
    Node *temp = map[index].head;
    while(temp){
        printf("%d %d\n",number,temp->number);
        temp = temp->next;
    }
}

int main(){
    int array_size,k;
    scanf("%d",&array_size);
    scanf("%d",&k);
    int *array = (int *)malloc(array_size*sizeof(int));
    if(!array){
        return 1;
    }
    for(int i=0;i<array_size;i++){
        scanf("%d",&array[i]);
    }
    hash_map *map = (hash_map *)calloc(k,sizeof(hash_map));
    if(!map){
        free(array);
        return 1;
    }
    for(int i =0;i<array_size;i++){
        int number = array[i];
        int remainder = number % k;
        int value = (k-remainder) % k;
        find_pairs(map,value,number);
        insert_in_map(map,remainder,number);
    }
    for(int i =0;i<array_size;i++){
        Node *temp = map[i].head;
        while(temp){
            Node *current = temp;
            temp = temp->next;
            free(current);
        }
    }
    free(array);
    free(map);
    return 0;
}