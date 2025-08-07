#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

typedef struct{
    char source[100];
    char destination[100];
} hash_map;

typedef struct{
    char source[100];
    char destination[100];
} reverse_map;

int string_length(char *word){
    int i=0;
    while(word[i]!='\0')
        i++;
    return i;
}

int main() {
    int no_of_tickets;
    scanf("%d",&no_of_tickets);
    hash_map *map = (hash_map *)malloc(10000 * sizeof(hash_map));
    if(!map){
        return 1;
    }
    reverse_map *rev_map = (reverse_map *)malloc(10000 * sizeof(reverse_map));
    if(!rev_map){
        free(map);
        return 1;
    }
    for(int index=0;index<no_of_tickets;index++){
        // scanf("%s -> %s",map[index].source,map[index].destination);
        scanf("%[^\n]s",map[index].source);
        int len1=string_length(map[index].source);
        len1--;
        while(map[index].source[len1]==' '){
            len1--;
        }
        len1++;
        map[index].source[len1]='\0';
        getchar();
        getchar();
        getchar();
        scanf("%[^\n]s",map[index].destination);
        getchar();
        int len2=string_length(map[index].destination);
        len2--;
        while(map[index].destination[len2]==' '){
            len2--;
        }
        len2++;
        map[index].destination[len2]='\0';
        strcpy(rev_map[index].source,map[index].destination);
        strcpy(rev_map[index].destination,map[index].source);
    }
    printf("\n");
    for(int index =0;index<no_of_tickets;index++){
        printf("%s -> %s\n",rev_map[index].source,rev_map[index].destination);
    }
    char start[100];
    for(int index = 0; index < no_of_tickets; index++){
        int is_start = 1;
        for(int iterator = 0; iterator < no_of_tickets; iterator++){
            if(strcmp(map[index].source, map[iterator].destination) == 0){
                is_start = 0;
                break;
            }
        }
        if(is_start) {
            strcpy(start, map[index].source);
            break;
        }
    }

    for(int index = 0; index < no_of_tickets; index++){
        for(int iterator = 0; iterator < no_of_tickets; iterator++){
            if(strcmp(start, map[iterator].source) == 0){
                printf("%s->%s", map[iterator].source, map[iterator].destination);
                if (index < no_of_tickets - 1){
                    printf(", ");
                }
                strcpy(start, map[iterator].destination);
                break;
            }
        }
    }
    printf("\n");
    free(map);
    free(rev_map);
    return 0;
}