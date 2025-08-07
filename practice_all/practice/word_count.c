#include<stdio.h>
#include<stdlib.h>
int main(){
    char *input =(char *)malloc(1024 * sizeof(char));
    if(!input){
        return 1;
    }
    fgets(input , 1024,stdin);
    int index=0,count=0,inword=0;
    while(input[index] !='\0' && input[index] != '\n' ){
        if(input[index] != ' ')
        {
            if(!inword){
                count++;
                inword =1;
            }
        }
        else{
            inword=0;
        }
        index++;
    }
    printf("Total Words are: %d",count);
    free(input);
    return 0;
}