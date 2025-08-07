#include<stdio.h>
#include<stdlib.h>

void push(char *stack, int *top, char ch){
    if(*top == 100 -1){
        printf("stack Overflow.\n");
        return;
    }
    stack[++(*top)] = ch;
}

char pop(char *stack, int *top){
    if(*top == -1){
        printf("Underflow.\n");
        return -1;
    }
    return stack[(*top)--];
}

int precedence(char ch){
    if(ch == '*' || ch == '/'){
        return 2;
    } else if(ch == '+' || ch == '-'){
        return 1;
    }
    return 0;
}

int main(){
    int top =-1;
    char *input = (char *)malloc(100 * sizeof(char));
    if(!input){
        return 1;
    }
    scanf("%[^\n]s",input);
    char *result = (char *)malloc(100 * sizeof(char));
    if(!result){
        return 1;
    }
    char *stack = (char *)malloc(100 * sizeof(char));
    if(!stack){
        free(input);
        return 1;
    }
    printf("%s",input);

    int index =0,result_index =0;
    while(input[index] != '\0'){
        if((input[index] >= 'A' && input[index]<= 'Z') || (input[index] >= 'a' && input[index]<= 'z')){
            result[result_index++] = input[index];
        } else if(input[index] == '('){
            push(stack,&top,input[index]);
        } else if(input[index] == ')'){
            while(top != -1 && stack[top] != '('){
                result[result_index++] = pop(stack,&top);
            }
            pop(stack,&top);
        } else if(input[index] == '*' || input[index] == '/' || input[index] == '+' || input[index] == '-'){
            while(top != -1 && precedence(stack[top]) >= precedence(input[index])){
                result[result_index++]= pop(stack,&top);
            }
            push(stack,&top,input[index]);
        }
        index++;
    }
    while (top != -1) {
        result[result_index++] = pop(stack, &top);
    }
    result[result_index]='\0';
    free(input);
    return 0;
}
