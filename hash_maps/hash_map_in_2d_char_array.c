#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX_LENGTH 100

typedef struct 
{
    char *name;
    int count;
} hash_map;

int map_search(hash_map map[], char *name, int map_size){
    for(int i=0;i<map_size;i++){
        if(strcmp(map[i].name,name) == 0){
            return i;
        }
    }
    return -1;
}

int main(){
    int rows,columns,i,j, map_size=0;
    hash_map *map;
    map=(hash_map *)malloc(100* sizeof(hash_map));\
    if(!map){
        return 1;
    }
    printf("Enter rows and columns: \n");
    scanf("%d %d",&rows,&columns);
    // char (*two_d_array)[columns][MAX_LENGTH+1]=malloc(rows * sizeof(*two_d_array));
    char ***two_d_array = (char ***)malloc(rows * sizeof(char **));
    for(int i=0;i<rows;i++){
        two_d_array[i]= (char **)malloc(columns * sizeof(char *));
        for(int j =0;j<columns;j++){
            two_d_array[i][j]= (char *)malloc((MAX_LENGTH+1) * sizeof(char));
        }
    }
    if(!two_d_array){
        free(map);
        return 1;
    }
    for(i=0;i<rows;i++){
        for(j=0;j<columns;j++){
            scanf("%s",two_d_array[i][j]);
        }
    }
    for(i=0;i<rows;i++){
        for(j=0;j<columns;j++){
            printf("%s ",two_d_array[i][j]);
        }
        printf("\n");
    }
    for(i=0;i<rows;i++){
        for(j=0;j<columns;j++){
            int index = map_search(map,two_d_array[i][j],map_size);
            if(index == -1){
                map[map_size].name= (char *)malloc((MAX_LENGTH+1) * sizeof(char));
                if(map[map_size].name==NULL){
                    for(int ext=0;ext<map_size;ext++){
                        free(map[ext].name);
                    }
                    free(map);
                    free(two_d_array);
                    return 1;
                }
                strcpy(map[map_size].name,two_d_array[i][j]);
                map[map_size].count=1;
                map_size++;
            }
            else{
                map[index].count++;
            }
        }
    }

    int found=0;
    for(i=0;i<map_size;i++){
        if(map[i].count>1){
            printf("%s : %d \n" ,map[i].name, map[i].count);
            found=1;
        }
        free(map[i].name);
    }
    if(!found){
        printf("No Duplicates found..!");
    }
    free(map);
    free(two_d_array);
    return 0;
}