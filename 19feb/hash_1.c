#include<stdio.h>
#include<stdlib.h>

typedef struct{
    int number;
    int count;
}hash_set;

int map_search(hash_set *map,int number,int map_size){
    for(int i=0;i<map_size;i++){
        if(map[i].number == number){
            return i;
        }
    }
    return -1;
}

int main(){
    int array_size,target,map_size =0,count =0;
    scanf("%d",&array_size);
    scanf("%d",&target);
    hash_set *map = (hash_set *)malloc(100 * sizeof(hash_set));
    int *array = (int *)malloc(array_size * sizeof(int));
    for (int i=0;i<array_size;i++){
        scanf("%d",&array[i]);
    }
    printf("\n");
    for(int i=0;i<array_size;i++){
        int number = array[i];
        int index = map_search(map,number,map_size);
        if(index == -1){
            map[map_size].number = number;
            map[map_size].count = 1;
            map_size++;
        } else{
            map[index].count++;
        }
    }
    printf("\n");
    for(int i=0;i<map_size;i++){
        printf("%d %d\n",map[i].number,map[i].count);
    }
    printf("\n");
    for(int i=0;i<map_size;i++){
        for(int j=i;j<map_size;j++){
            if(i == j && map[i].count >= 2 && map[i].number * 2 == target){
                printf("%d %d\n",map[i].number,map[i].number);
                map[i].count = 1;
                count++;
            } else if(i != j && map[i].count > 0 && map[j].count > 0 && map[i].number + map[j].number == target){
                printf("%d %d\n",map[i].number , map[j].number);
                map[i].count = 0;
                map[j].count = 0;
                count++;
            }
        }
    }
    printf("Total Pairs are : %d\n",count);
    free(array);
    return 0;
}