#include<stdio.h>
#include<stdlib.h>

void add_bookmark(int *Bookshell, int *page,int shell_size){
    int page_no;
    printf("Enter Page no: \n");
    scanf("%d",&page_no);
    if(*page == shell_size-1){
        printf("Bookshell Full.\n");
    }
    (*page)++;
    Bookshell[*page]= page_no;
}

void delete_bookmark(int *Bookshell, int *page){
    if(*page == -1){
        printf("No Bookmarks.\n");
    }
    int data = Bookshell[*page];
    (*page)--;
    printf("Page %d read.\n",data);
}

void display(int *Bookshell, int *page){
    if(*page == -1){
        printf("No Bookmarks.\n");
    }
    for(int i = *page; i>=0;i--){
        printf("%d ",Bookshell[i]);
    }
    printf("\n");
}

int main(){
    int choice,page = -1, no_of_commands,shell_size = 100;
    int *Bookshell = (int *)malloc(shell_size * sizeof(int));
    scanf("%d",&no_of_commands);
    while(no_of_commands){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            add_bookmark(Bookshell,&page,shell_size);
            break;

            case 2:
            delete_bookmark(Bookshell,&page);
            break;

            case 3:
            display(Bookshell,&page);
            break;

            case 4:
            free(Bookshell);
            return 1;
            break;

            default:
            printf("Invalid Choice.\n");
            break;
        }
    }
    free(Bookshell);
    return 0;
}