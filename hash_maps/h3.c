#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
    int number;
    int count;
}hash_map;

int hash_function(int number, int k) {
    return number % k;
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
        if(map[value].number>0){
            printf("%d %d\n",number,map[value].number);
        }
        if(map[remainder].count == 0){
            map[remainder].number = number;
            map[remainder].count = 1;
        }
    }
    free(input_array);
    free(map);
    return 0;
}

    