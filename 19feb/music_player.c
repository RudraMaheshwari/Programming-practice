#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
    char **song;
    int top;
}Stack;

void push(Stack **stk,char *string){
    char *word = (char *)malloc(100 * sizeof(char));
    int length = strlen(string);
    int word_index =0;
    int i;
    for(i=0;i<length;i++){
        if(string[i] == '<'){
            break;
        }
    }
    i++;
    while(string[i] != '>'){
        word[word_index++] = string[i];
        i++;
    }
    word[word_index] = '\0';
    (*stk)->top++;
    (*stk)->song[(*stk)->top] = (char *)malloc(100 *sizeof(char));
    strcpy((*stk)->song[(*stk)->top],word);
}

void pop(Stack **stk,char *string){
    if((*stk)->top == -1){
        printf("Empty List.\n");
        return;
    }
    printf("Popped Song: %s\n",(*stk)->song[(*stk)->top]);
    (*stk)->top--;
}

void display(Stack *stk){
    if(stk->top == -1){
        printf("Song List is Empty.\n");
        return;
    }
    for(int i=stk->top;i>=0;i--){
        printf("Song : %s\n",stk->song[i]);
    }
    printf("\n");
}

int main(){
    Stack *s = (Stack *)malloc(100 *sizeof(Stack));
    s->top = -1;
    int choice,no_of_op;
    scanf("%d",&no_of_op);
    getchar();

    s->song=(char**)malloc(sizeof(char*)*100);
    char *input = (char *)malloc(100 * sizeof(char));
    while(no_of_op){
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1:
            scanf("%[^\n]",input);
            getchar();
            if(strncmp(input,"ADD",3) == 0){
                push(&s,input);
            } else{
                printf("Invalid Command.\n");
            }
            break;

            case 2:
            scanf("%[^\n]",input);
            getchar();
            if(strncmp(input,"DELETE",6) == 0){
                pop(&s,input);
            } else{
                printf("Invalid Command.\n");
            }
            break;

            case 3:
            scanf("%[^\n]",input);
            getchar();
            if(strncmp(input,"DISPLAY",7) == 0){
                display(s);
            } else{
                printf("Invalid Command.\n");
            }
            break;

            case 4:
            printf("Exit.\n");
            return 0;

            default:
            printf("Invalid Choice.\n");
            break;
        }
        no_of_op--;
    }
    return 0;
}