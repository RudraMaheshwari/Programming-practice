#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct {
    char *word;
    int count;
} hash_map;

int map_search(hash_map map[],char *word, int map_size){
    for(int i=0;i<map_size;i++){
        if(strcmp(map[i].word ,word)==0){
            return i;
        }
    }
    return -1;
}

int main(){
    hash_map *map = (hash_map *)malloc(100 * sizeof(hash_map));
    int map_size=0;
    char *input_string = (char *)malloc(1024 * sizeof(char));
    if(!input_string){
        return 1;
    }
    scanf("%[^\n]s",input_string);

    char *word=(char *)malloc(100*sizeof(char));
    if(!word){
        free(map);
        free(input_string);
        return 1;
    }
    int i=0;
    int j=0;
    while(input_string[i] != '\0'){
        if(input_string[i] != ' '){
            word[j]= input_string[i];
            j++;
        }
        else if(j>0){
            word[j]='\0';
            j=0;
            int index = map_search(map, word, map_size);
            if(index == -1){
                map[map_size].word = (char *)malloc(40 * sizeof(char));
                if(!map[map_size].word){
                    for(int i=0;i<map_size;i++){
                        free(map[i].word);
                    }
                    free(word);
                    free(input_string);
                    return 1;
                }
                strcpy(map[map_size].word,word);
                map[map_size].count =1;
                map_size++;
            } else{
                map[index].count++;
            }
        }
        i++;
    }
    if(j>0){
        word[j]='\0';
        int index = map_search(map, word, map_size);
            if(index == -1){
                map[map_size].word = (char *)malloc(40 * sizeof(char));
                if(!map[map_size].word){
                    for(int i=0;i<map_size;i++){
                        free(map[i].word);
                    }
                    free(word);
                    free(map);
                    free(input_string);
                    return 1;
                }
                strcpy(map[map_size].word,word);
                map[map_size].count =1;
                map_size++;
            } else{
                map[index].count++;
            }
    }
            
    for(int i=0; i< map_size;i++){
        printf("%s : %d\n",map[i].word,map[i].count);
    }
    for(int i=0;i<map_size;i++){
        free(map[i].word);
    }
    free(word);
    free(map);
    free(input_string);
    return 0;
}
