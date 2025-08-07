#include <stdio.h>
#include<stdlib.h>
 
typedef struct stack stack;
struct stack
{
    int * array;
    int top;
    int size;
};
 
void insertAtTop(stack** s)
{
    if((*s)->top==(*s)->size-1)
    {
        printf("stack overflow\n");
        return;
    }
    int data;
    printf("enter data:\n");
    scanf("%d",&data);
    (*s)->top++;
    (*s)->array[(*s)->top]=data;
}
void insertSolve(stack** s,int data)
{
    if((*s)->top==-1)
    {
        (*s)->top++;
        (*s)->array[(*s)->top]=data;
        return;
    }
    int value=(*s)->array[(*s)->top];
    (*s)->top--;
    insertSolve(&(*s),data);
    (*s)->top++;
    (*s)->array[(*s)->top]=value;
}
 
void insertAtBottom(stack** s)
{
    if((*s)->top==(*s)->size-1)
    {
        printf("stack overflow\n");
        return;
    }
    int data;
    printf("enter data:\n");
    scanf("%d",&data);
    if((*s)->top==-1)
    {
        (*s)->top++;
        (*s)->array[(*s)->top]=data;
        return;
    }
    insertSolve(&(*s),data);
 
    
}
 
void deleteFromTop(stack** s)
{       
        if((*s)->top==-1){
            printf("stack underflow\n");
            return;
        }
        int value=(*s)->array[(*s)->top];
        printf("delete %d\n",value);
        (*s)->top--;
}
 
void deleteFromBottom(stack** s)
{
    if((*s)->top==-1){
            printf("stack underflow\n");
            return;
        }
    int size=(*s)->top;
    for(int i=0;i<size;i++)
    {
        (*s)->array[i]=(*s)->array[i+1];
    }
    (*s)->top--;
}
void peek(stack** s)
{
    if((*s)->top==-1){
            printf("stack underflow\n");
            return;
        }
    printf("peek:%d\n",(*s)->array[(*s)->top]);
}
 
void print(stack **s)
{
    int start=0;
    int end=(*s)->top;
    for(int i=end;i>=0;i--)
    {
        printf("%d ",(*s)->array[i]);
    }
    printf("\n");
}
int main() {
    stack* s=(stack*)malloc(sizeof(stack));
    s->array=(int*)malloc(sizeof(int)* 100);
    s->top=-1;
    s->size=5;
    int m;
    printf("Enter number of operations:");
    scanf("%d",&m);
    for(int i=0;i<m;i++)
    {
        int choice;
        printf("Enter choice:");
        scanf("%d",&choice);
        if(choice==1)
        {
            insertAtTop(&s);
        }
        else if(choice==2){
            insertAtBottom(&s);
        }
        else if(choice==3){
            deleteFromTop(&s);
        }
        else if(choice==4){
             deleteFromBottom(&s);
        }
        else if(choice==5){
            print(&s);
        }
        else if(choice==6){
            peek(&s);
        }
        else{
            break;
        }
    }
    return 0;
}