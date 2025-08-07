#include<stdio.h>
#include<string.h>
#include<stdlib.h>
 
void push(char ch, char * stack , int *top,int size){
    if(*top == size){
        printf("overflow");
        return;
    }
    else{
        stack[++(*top)] = ch;
    }
}
 
char pop(char *stack,int *top){
    char ch;
    if(*top == -1){
        printf("UnderFlow");
        return -1;
    }
    else{
        ch = stack[(*top)--];
    }
    return ch;
}
 
int prec(char ch){
    if(ch == '^') return 3;
    else if(ch == '*' || ch == '/')return 2;
    else if(ch =='+' || ch == '-')return 1;
    return 0;
}
 
void reverseString(char *str){
    int left = 0;
    int right = strlen(str) -1;
    char ch;
    while(left < right){
        ch = str[left];
        str[left] = str[right];
        str[right] = ch;
        left++;
        right--;
    }
    for(int i =0;i<strlen(str);i++){
        if(str[i] == '(')
        str[i] = ')';
        else if(str[i] == ')')
        str[i] = '(';
    }
 
}
 
int main(){
    char str[100];
    scanf("%s",str);
    int length = strlen(str);
    int top = -1,idx = 0;
    char *result = (char *)malloc((length + 1) * sizeof(char));
    char *stack = (char *)malloc(length * sizeof(char));
 
    for(int i =0;i<strlen(str);i++){
        printf("%c",str[i]);
    }
    printf("\n");
 
    for(int i =0;str[i] != '\0';i++){
        if ((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z'))
        {
            result[idx++] = str[i];
        }
        else if(str[i] == '('){
            push(str[i],stack,&top,length);
        }
        else if(str[i] == ')'){
            while(stack[top] != '('){
                result[idx++] = pop(stack,&top);
            }
            pop(stack,&top);
        }
        else{
            if(str[i] == '^'){
                while(top != -1 && prec(str[i]) <= prec(stack[top])){
                    result[idx++] = pop(stack,&top);
                }
            }
            else{
                while(top != -1 && prec(str[i]) < prec(stack[top])){
                    result[idx++] = pop(stack,&top);
                }
                }
            }
            push(str[i], stack, &top, length);
        }
   
    while(top != -1){
        result[idx++] = pop(stack,&top);
    }
    reverseString(result);
    printf("%s",result);
 
    return 0;
 
}