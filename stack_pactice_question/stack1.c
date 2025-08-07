#include<stdio.h>
#include<stdlib.h>

void add_bookmark(int *Bookshell, int *page,int shell_size,int page_no){
    if(*page == shell_size-1){
        printf("Bookshell Full.\n");
    }
    (*page)++;
    Bookshell[*page]= page_no;
}

int delete_bookmark(int *Bookshell, int *page){
    if(*page == -1){
        printf("No Bookmarks.\n");
        return 1;
    }
    int data = Bookshell[(*page)];
    (*page)--;
    return data;
}

void sort_integer(int *stack,int *top,int number,int shell_size){
    if(*top == -1 || (*top != -1 && stack[*top] < number)){
        add_bookmark(stack,top,shell_size,number);
        return;
    }
    int new_num = delete_bookmark(stack,top);
    sort_integer(stack,top,number,shell_size);
    add_bookmark(stack,top,shell_size,new_num);
}


void sort_stack(int *stack,int *top,int shell_size){
    if(*top == -1){
        return;
    }
    int number = delete_bookmark(stack,top);
    sort_stack(stack,top,shell_size);
    sort_integer(stack,top,number,shell_size);
}

void display(int *Bookshell, int *page,int shell_size){
    int *array = (int *)malloc(shell_size * sizeof(int));
    int new_top = *page;
    for(int i =0;i<=*page;i++){
        array[i]= Bookshell[i];
    }
    sort_stack(array,&new_top,shell_size);
    if(new_top == -1){
        printf("No Bookmarks.\n");
    }
    for(int i = new_top; i>=0;i--){
        printf("%d ",array[i]);
    }
    printf("\n");
}

int main(){
    int choice,page = -1, no_of_commands,shell_size = 100,deleted,page_no;
    int *Bookshell = (int *)malloc(shell_size * sizeof(int));
    scanf("%d",&no_of_commands);
    while(no_of_commands){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            printf("Enter Page no: \n");
            scanf("%d",&page_no);
            add_bookmark(Bookshell,&page,shell_size,page_no);
            break;

            case 2:
            deleted = delete_bookmark(Bookshell,&page);
            printf("Page %d read.\n",deleted);
            break;

            case 3:
            display(Bookshell,&page,shell_size);
            break;

            case 4:
            free(Bookshell);
            return 1;
            break;

            default:
            printf("Invalid Choice.\n");
            break;
        }
        no_of_commands--;
    }
    free(Bookshell);
    return 0;
}