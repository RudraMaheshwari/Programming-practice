#include<stdio.h>
#include<stdlib.h>
int main(){
    char *input =(char *)malloc(1024 * sizeof(char));
    if(!input){
        return 1;
    }
    fgets(input,1024,stdin);
    int index=0,int_arr[100],j=0;
    while (input[index] != '\0')
    {
        if((input[index] >='0' && input[index]<='9')  || input[index] == '-'){
            int number =0;
            int is_negative=1;
            if(input[index]=='-'){
                is_negative=-1;
                index++;
            }
            while(input[index] >='0' && input[index]<='9'){
                number=number *10 +(input[index]-'0');
                index++;
            }
            int_arr[j++]=number*is_negative;
        }
        index++;
    }
    for(int i=0;i<j;i++){
        printf("%d",int_arr[i]);
    }
    free(input);
    return 0;
}