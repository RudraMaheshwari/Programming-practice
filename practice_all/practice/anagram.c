#include<stdio.h>
#include<stdlib.h>

int string_compare(char *string1,char *string2){
    int index =0;
    while(string1[index] !='\0' && string2[index] != '\0'){
        char c1=string1[index];
        char c2=string2[index];
        if(c1 >= 'A' && c1<='Z'){
            c1+= ('a'-'A');
        }
        if(c2 >= 'A' && c2<='Z'){
            c2+= ('a'-'A');
        }
        if(c1 != c2){
            return 0;
        }
        index++;
    }
    return (string1[index] =='\0' && string2[index] == '\0');
}

int string_length(char *string){
    int index=0;
    while(string[index] != '\0'){
        index++;
    }
    return index;
}

void bubble_sort(char *string){
    int length = string_length(string);
    for(int i=0;i<length-1;i++){
        for(int j=0;j<length-i-1;j++){
            if(string[j]>string[j+1]){
                int temp=string[j];
                string[j]= string[j+1];
                string[j+1]=temp;
            }
        }
    }
}
int is_anagram(char *string1, char *string2){
    if(string_length(string1) != string_length(string2)){
        return 0;
    }
    bubble_sort(string1);
    bubble_sort(string2);
    
    return string_compare(string1,string2)==1;
}

int main(){
    char *string1 =(char *)malloc(50 *sizeof(char));
    if(!string1){
        return 1;
    }
    scanf("%s",string1);
    getchar();
    char *string2 =(char *)malloc(50 *sizeof(char));
    if(!string2){
        free(string1);
        return 1;
    }
    scanf("%s",string2);
    getchar();

    if(is_anagram(string1,string2)){
        printf("Is Anagram.");
    } else{
        printf("Is not Anagram.");
    }
    free(string1);
    free(string2);
    return 0;
}