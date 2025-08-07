#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

typedef struct{
    char source[101];
    char destination[101];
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
    char *input = (char *)malloc(202 * sizeof(malloc));
    char source[101];
    char destination[101];
    for(int index=0;index<no_of_tickets;index++){
        scanf(" %[^\n]", input);
        int str_index = 0, source_index =0,destination_index =0;
        while (input[str_index] != '-' && input[str_index] != '\0') {
            source[source_index++] = input[str_index++];
        }
        source[source_index] = '\0';
        str_index += 2;
        while (input[str_index] != '\0') {
            if(input[str_index] == ' '){
                str_index++;
            }
            destination[destination_index++] = input[str_index++];
        }
        destination[destination_index] = '\0';  
        strcpy(map[index].source,source);
        strcpy(map[index].destination, destination);
        strcpy(rev_map[index].source,map[index].destination);
        strcpy(rev_map[index].destination,map[index].source);
    }
    printf("\n");
    for(int index =0;index<no_of_tickets;index++){
        printf("%s -> %s\n",map[index].source,map[index].destination);
    }
    printf("\n");
    for(int index =0;index<no_of_tickets;index++){
        printf("%s -> %s\n",rev_map[index].source,rev_map[index].destination);
    }
    printf("\n");
    char start[100];
    for(int index = 0; index < no_of_tickets; index++){
        int is_start = 1;
        for(int iterator = 0; iterator < no_of_tickets; iterator++){
            printf("%s %s\n",map[index].source,map[iterator].destination);
            if(strcmp(map[index].source, map[iterator].destination) == 0){
                is_start = 0;
                break;
            }
        }
        if(is_start) {
            strcpy(start, map[index].source);
            printf("%s",start);
            break;
        }
    }

    for(int index = 0; index < no_of_tickets; index++){
        for(int iterator = 0; iterator < no_of_tickets; iterator++){
            if(strcmp(start, map[iterator].source) == 0){
                printf("%s->%s", map[iterator].source, map[iterator].destination);
                break;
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