#include<stdio.h>
#include<stdlib.h>

int is_valid(char *input){
    int num_count =0;
    int dot_count=0;
    int index=0;
    while(input[index] != '\0'){
        int digit_count=0, number=0;
        int leading_zero= (input[index] == '0');
        while(input[index]>='0' && input[index]<='9'){
            number = number * 10 + (input[index] - '0');
            digit_count++;
            index++;
        }
        if(leading_zero && digit_count>0){
            return 0;
        }
        if(digit_count == 0 || digit_count>3 || number<0 || number>256){
            return 0;
        }
        num_count++;
        if(input[index] == '.'){
            dot_count++;
            index++;
        }else if(input[index]!='\0'){
            return 0;
        }
    }
    return (dot_count ==3 && num_count==4);
}

int main(){
    char *input= (char *)malloc(16*sizeof(char));
    if(!input){
        return 1;
    }
    scanf("%s",input);
    if(is_valid(input)){
        printf("valid ipv4.\n");
    }else{
        printf("Invalid Ipv4.\n");
    }
    return 0;
}