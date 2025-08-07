#include<stdio.h>
#include<stdlib.h>

typedef struct{
    char character;
    int count;
} hash_map;

// int string_compare(char string1, char string2){
//     while(string1 != '\0' && string2 != '\0'){
//         char c1=string1;
//         char c2=string2;
//         if(c1>='A' && c1<='Z'){
//             c1+= ('a'-'A');
//         }
//         if(c2>='A' && c2<='Z'){
//             c2+= ('a'-'A');
//         }
//         if(c1 != c2){
//             return 0;
//         }
//     }
//     return (string1 == '\0' && string2 == '\0');
// }

// void string_copy(char dest,char src){
//     int index=0;
//     while(src != '\0'){
//         dest=src;
//     }
//     dest= '\0';
// }

int map_search(hash_map map[], char ch, int map_size){
    for(int i=0;i<map_size;i++){
        if(map[i].character == ch){
            return i;
        }
    }
    return -1;
}

int main(){
    char *input_string = (char *)malloc(1024 * sizeof(char));
    if(!input_string){
        return 1;
    }
    scanf("%s",input_string);
    getchar();
    hash_map *map = (hash_map *)malloc(100 * sizeof(hash_map));
    if(!map){
        free(input_string);
        return 1;
    }
    int map_size=0;
    for(int i=0; input_string[i] != '\0';i++){
        char curr_ch = input_string[i];
        int index= map_search(map,curr_ch,map_size);
        if(index == -1){
            map[map_size].character = curr_ch;
            map[map_size].count =1;
            map_size++;
        }
        else{
            map[index].count++;
        }
    }
    for(int i=0;i<map_size;i++){
        printf("%c: %d\n",map[i].character,map[i].count);
    }
    free(map);
    free(input_string);
    return 0;
}