#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
    char **song;
    int top;
}Stack;

void push(Stack **stk,char *string){
    char *song = (char *)malloc(100 * sizeof(char));
    int length = strlen(string);
    int song_index =0,i;
    for(i=0;i<length;i++){
        if(string[i] == '<'){
            break;
        }
    }
    i++;
    while(string[i] != '>'){
        song[song_index++] = string[i];
        i++;
    }
    song[song_index] ='\0';
    (*stk)->top++;
    (*stk)->song[(*stk)->top] = (char *)malloc(100 * sizeof(char));
    strcpy((*stk)->song[(*stk)->top],song);
    printf("Playing song: %s\n",(*stk)->song[(*stk)->top]);
}

void pop(Stack **stk,char *string){
    if((*stk)->top == -1){
        printf("Empty Song List.\n");
        return;
    }
    printf("Removing Song: %s\n",(*stk)->song[(*stk)->top]);
    (*stk)->top--;
}

void display(Stack *stk){
    if(stk->top == -1){
        printf("Empty Song List.\n");
        return;
    }
    for(int i = stk->top ;i>=0;i--){
        printf("Song %s\n",stk->song[i]);
    }
    printf("\n");
}

int main(){
    Stack *stk = (Stack *)malloc(100 * sizeof(Stack));
    stk->top = -1;
    stk->song = (char **)malloc(100 * sizeof(char*));
    char *input = (char *)malloc(100 *sizeof(char));
    int no_of_op;
    scanf("%d",&no_of_op);
    getchar();
    for(int i=0;i<no_of_op;i++){
        scanf("%[^\n]",input);
        getchar();
        if(input[0]== 'A'){
            push(&stk,input);
        }else if(input[0] == 'D' && input[1] == 'E'){
            pop(&stk,input);
        }else if(input[0] == 'D' && input[1] == 'I'){
            display(stk);
        }else{
            printf("Invalid Command.\n");
        }
    }
    free(stk);
    free(input);
    return 0;
}
