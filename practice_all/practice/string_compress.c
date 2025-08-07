#include<stdio.h>
#include<stdlib.h>

int string_length(char *string){
    int length=0;
    while(string[length] !='\0'){
        length++;
    }
    return length;
}

void compress_string(char *string){
    int length= string_length(string);
    for(int i=0;i<length;i++){
        char current_char= string[i];
        int count= 1;
        while(i+1<length && string[i] == string[i+1]){
            count++;
            i++;
        }
        printf("%c",current_char);
        if(count>1){
            printf("%d",count);
        }
    }
}

int main(){
    char *input=(char *)malloc(100 *sizeof(char));
    if(!input){
        return 1;
    }
    scanf("%s",input);
    getchar();
    compress_string(input);
    return 0;
}