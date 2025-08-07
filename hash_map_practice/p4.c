#include<stdio.h>
#include<stdlib.h>
 
typedef struct Node {
    int value;
    struct Node *next;
} Node;
 
typedef struct {
    int capacity;
    Node **arr;
} hashmap;
 
void initialize_map(hashmap *map,int size){
    map->capacity = size;
    map->arr = (Node **)calloc(size , sizeof(Node*));
    for(int i = 0;i<size;i++){
        map->arr[i] = NULL;
    }
}
 
Node *create_Node(int value){
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}
 
int hash_Function(hashmap *map,int k){
    return k % map->capacity;
}
int main(){
    int k,size;
    printf("Enter the value of k: ");
    scanf("%d",&k);
    printf("Enter the size of array : ");
    scanf("%d",&size);
    int arr[size];
    printf("Enter the elements of the array : ");
    for(int i =0;i<size;i++){
        scanf("%d",&arr[i]);
    }
    hashmap *map = (hashmap *)malloc(sizeof(hashmap));
    initialize_map(map,k);
 
    for(int i =0;i<size;i++){
        Node *newNode = create_Node(arr[i]);
        int idx = hash_Function(map,arr[i]);
        int compliment = k - idx;
        Node *temp = map->arr[compliment];
            while(temp != NULL){
                if(temp->value ==arr[i])
                printf("(%d , %d) ",temp->value,arr[i]);
                temp = temp ->next;
            }
            printf("\n");
            if(map->arr[idx]==NULL)
        {
            map->arr[idx]=newNode;
        }
        else{
            newNode->next=map->arr[idx];
            map->arr[idx]=newNode;
        }
    }
   
    for(int i=0;i<map->capacity;i++)
    {
        Node* curr=map->arr[i];
        printf("%d : " ,i);
        while(curr!=NULL)
        {
            printf("%d ", curr->value);            
            curr=curr->next;
        }
       
        printf("\n");
    }
   
}