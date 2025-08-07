#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

typedef struct {
    char *name;
    char *number;
    int present;
}Map;

int map_search(Map map[],int map_size,char *name){
    for(int index=0;index<map_size;index++){
        if(strcmp(map[index].name,name)==0 && map[index].present==1){
            return index;
        }
    }
    return -1;
}

void add_contact(char details[],int start, Map map[], int *map_index){
    char *name=(char *)malloc(sizeof(char));
    int name_index=0;
    while(details[start]!='\"'){
        name=(char*)realloc(name,(name_index+1)*sizeof(char));
        name[name_index++]=details[start++];
    }
    name=(char*)realloc(name,(name_index+1)*sizeof(char));
    name[name_index]='\0';
    start=start+3;
    char *number=(char *)malloc(sizeof(char));
    int number_index=0;
    while(details[start]!=')'){
        number=(char *)realloc(number,(number_index+1)*sizeof(char));
        number[number_index++]=details[start++];
    }
    int index=map_search(map,(*map_index),name);
    if(index!=-1){
        strcpy(map[index].number,number);
        return ;
    }
    number=(char *)realloc(number,(number_index+1)*sizeof(char));
    number[number_index]='\0';
    map[*map_index].name=(char *)malloc((name_index+1)*sizeof(char));
    map[*map_index].number=(char *)malloc((number_index+1)*sizeof(char));
    strcpy(map[*map_index].name,name);
    strcpy(map[*map_index].number,number);
    map[*map_index].present=1;
    (*map_index)++;
}

void delete_map(Map map[],int map_size,char* name){
    for(int index=0;index<map_size;index++){
        if(strcmp(map[index].name,name)==0){
            map[index].present=0;
            return;
        }
    }
}

int main() {
    Map map[1000000];
    int map_index=0;
    int number_of_operations;
    scanf("%d",&number_of_operations);
    while(getchar()==' ');
    while(number_of_operations--){
        char details[200];
        fgets(details,sizeof(details),stdin);
        details[strcspn(details,"\n")]='\0';
        
        if(strncmp(details,"add",3)==0){
            add_contact(details,5,map,&map_index);
            printf("Success\n");
        }

        else if(strncmp(details,"search",6)==0){
            int start=8;
            char *name=(char *)malloc(sizeof(char));
            int name_index=0;
            while(details[start]!='\"'){
                name=(char*)realloc(name,(name_index+1)*sizeof(char));
                name[name_index++]=details[start++];
            }
            name[name_index]='\0';
            int index=mp_search(map,map_index,name);
            if(index==-1){
                printf("Not Found\n");
            }
            else{
                printf("%s\n",map[index].number);
            }
        }

        else if(strncmp(details,"delete",6)==0){
            int start=8;
            char *name=(char *)malloc(sizeof(char));
            int name_index=0;
            while(details[start]!='\"'){
                name=(char*)realloc(name,(name_index+1)*sizeof(char));
                name[name_index++]=details[start++];
            }
            name[name_index]='\0';
            int idx=map_search(map,map_index,name);
            if(idx==-1){
                printf("Not Found\n");
            }
            else{
                delete_map(map,map_index,name);
                printf("Success\n");
            }
        }
    }
    return 0;
}