#include<stdio.h>
#include<stdlib.h>
#define MAX_LENGHT 50
// int string_lenght(char string[]){
//     int i=0;
//     while(string[i]!='\0'){
//         i++;
//     }
//     return i;
// }

int string_compare(char *string1, char *string2){
    int i =0;
    while(string1[i] != '\0' && string2[i] != '\0'){
        char c1 = string1[i];
        char c2= string2[i];
        if(c1 >= 'A' && c1<='Z'){
            c1 += ('a'-'A');
        }
        if(c2 >= 'A' && c2<='Z'){
            c2 += ('a'-'A');
        }
        if(c1 != c2){
            return 0;
        }
        i++;
    }
    return (string1[i] == '\0' && string2[i] == '\0');
}

void string_copy(char dest[], char src[]){
    int index=0;
    while (src[index] != '\0')
    {
        dest[index]=src[index];
        index++;
    }
    dest[index]='\0';   
}

typedef struct{
    char *f_name;
    int count;
} hash_map;

int map_search(hash_map map[], char *name, int map_size){
    for(int i=0;i<map_size;i++){
        if(string_compare(map[i].f_name,name)==1){
            return i;
        }
    }
    return -1;
}

int main(){
    hash_map *map = (hash_map *)malloc(100 * sizeof(hash_map));
    int map_size=0, rows,columns,i,j;
    if(!map){
        return 1;
    }
    printf("Enter rows and columns:\n");
    scanf("%d %d",&rows,&columns);
    char (*fruit_array)[columns][MAX_LENGHT+1]=malloc(rows*sizeof(*fruit_array));
    if(!fruit_array){
        free(map);
        return 1;
    }
    printf("Enter Array elemnts:\n");
    for(i=0;i<rows;i++){
        for(j=0;j<rows;j++){
            scanf("%s",fruit_array[i][j]);
        }
    }
    printf("2D Array elemnts:\n");
    for(i=0;i<rows;i++){
        for(j=0;j<rows;j++){
            printf("%s ",fruit_array[i][j]);
        }
        printf("\n");
    }
    for(i=0;i<rows;i++){
        for(j=0;j<rows;j++){
            int index = map_search(map,fruit_array[i][j],map_size);
            if(index == -1){
                map[map_size].f_name = (char *)malloc(40 * sizeof(char));
                if(!map[map_size].f_name){
                    for(int k=0;k<map_size;k++){
                        free(map[k].f_name);
                    }
                    free(map);
                    free(fruit_array);
                    return 1;
                }
                string_copy(map[map_size].f_name,fruit_array[i][j]);
                map[map_size].count =1;
                map_size++;
            }
            else{
                map[index].count++;
            }
        }
    }

    printf("After Map Evaluation:\n");
    for(int i=0;i<map_size;i++){
        printf("%s : %d\n",map[i].f_name,map[i].count);
    }
    return 0;
}