#include<stdio.h>
#include<stdlib.h>

int is_digit(char ch){
    return (ch>='0' && ch<= '9');
}

int is_upper(char ch){
    return (ch>='A' && ch<= 'Z');
}

int is_lower(char ch){
    return (ch>='a' && ch<= 'z');
}

int string_length(char string[]){
    int index=0;
    while(string[index]!='\0'){
        index++;
    }
    return index;
}

int calculate_steps(char *password){
    int length = string_length(password);
    int isLower =0,isUpper=0,isDigit =0,repeated =0, replaced=0, missing=0, steps=0;

    for(int index =0; index< length;index++){
        if(is_digit(password[index])){
            isDigit=1;
        }
        if(is_upper(password[index])){
            isUpper=1;
        }
        if(is_lower(password[index])){
            isLower=1;
        }

        if(index>2 && password[index]== password[index-1] && password[index] == password[index-2]){
            repeated++;
            index++;
        }
    }

    missing = 3-(isDigit+isLower+isUpper);

    
    if(length < 6){
        if(missing > (6-length)){
            return missing;
        }
        else{
            return (6-length);
        }
    }
    else if(length> 20){
        int excessive_input = length-20;
        int reduce_repeating_steps ;
        if(repeated > excessive_input){
            reduce_repeating_steps = excessive_input;
        }
        else{
            reduce_repeating_steps = repeated;
        }
        int total_replacing= excessive_input - reduce_repeating_steps;
        int new_count ;
        if(missing > total_replacing){
            new_count = missing;
        }
        else{
            new_count = total_replacing;
        }
        int steps = excessive_input + new_count;
    }
    else{
        if(missing>repeated){
            steps = missing;
        }
        else{
            steps = repeated;
        }
    }
    return steps;
}

int main(){
    char *password = (char *)malloc(51*sizeof(char));
    if(!password){
        return 1;
    }
    printf("Enter a password:\n");
    scanf("%[^\n]s",password);
    int steps = calculate_steps(password);
    printf("Steps Required: %d",steps); 
    return 0;
}