#include<stdio.h>
#include<stdlib.h>
#define MAX 100

typedef struct{
    char song[MAX][MAX];
    int top;
}SongStack;

void init_stack(SongStack *stack){
    stack->top = -1;
}

int main(){

}