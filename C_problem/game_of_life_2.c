#include<stdio.h>
#include<stdlib.h>
#define MAX 25

void parse_input_string(char *input_string, int *rows, int *columns, int grid_board[MAX][MAX]){
    int row=0,column=0;
    const char *pointer = input_string;
    *rows=0;
    *columns=0;

    if(*pointer == '['){
        pointer++;
    }
    while(*pointer){
        if(*pointer == '['){
            column=0;
            pointer++;
            while(*pointer != ']' && *pointer){
                if(*pointer>='0' && *pointer<='9'){
                    int number=0;
                    while(*pointer>='0' && *pointer<='9'){
                        number = number *10+ (*pointer - '0');
                        pointer++;
                    }
                    grid_board[row][column++] = number;
                }else{
                    pointer++;
                }
            }
            if(column>0){
                if(*columns ==0){
                    *columns = column;
                }
                row++;
            }
            if(*pointer ==']'){
                pointer++;
            }
        }else{
            pointer++;
        }
    }
    *rows=row;
}

int count_live_members(int grid_board[MAX][MAX], int rows,int columns, int x, int y){
    int live_count = 0;
    if(x>0 && y>0 && grid_board[x-1][y-1]== 1){
        live_count++;
    }
    if(x>0 && grid_board[x-1][y]== 1){
        live_count++;
    }
    if(x>0 && y<columns-1 && grid_board[x-1][y+1]== 1){
        live_count++;
    }
    if(y>0 && grid_board[x][y-1]== 1){
        live_count++;
    }
    if(y<columns-1 && grid_board[x][y+1]== 1){
        live_count++;
    }
    if(x<rows-1 && y>0 && grid_board[x+1][y-1]== 1){
        live_count++;
    }
    if(x<rows-1 && grid_board[x+1][y]== 1){
        live_count++;
    }
    if(x<rows-1 && y<columns-1 && grid_board[x+1][y+1]== 1){
        live_count++;
    }
    return live_count;
}

void evaluate_next_grid(int grid_board[MAX][MAX], int rows, int columns){
    int temporary_grid[MAX][MAX]={0};
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            int live_count = count_live_members(grid_board,rows,columns,i,j);

            if(grid_board[i][j]==1){
                if(live_count<2 || live_count>3){
                    temporary_grid[i][j]=0;
                }
                else{
                    temporary_grid[i][j]=1;
                }
            }
            else{
                if(live_count == 3){
                    temporary_grid[i][j]=1;
                }
            }
        }
    }

    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            grid_board[i][j] = temporary_grid[i][j];
        }
    }
}

void print_next_grid(int grid_board[MAX][MAX],int rows,int columns){
    printf("[");
    for(int i=0;i<rows;i++){
        printf("[");
        for(int j=0;j<columns;j++){
            printf("%d",grid_board[i][j]);
            if(j+1< columns){
                printf(" ");
            }
        }
        printf("]");
        if(i+1< rows){
            printf(",");
        }
    }
    printf("]\n");
}

int main(){
    char *input_string = (char *)malloc(1024 *sizeof(char));
    if(!input_string){
        return 1;
    }
    // printf("Enter 2d array: \n");
    fgets(input_string, 1024, stdin);
    int grid_board[MAX][MAX], rows,columns;
    parse_input_string(input_string, &rows, &columns, grid_board);
    // for(int i=0;i<rows;i++){
    //     for(int j=0;j<columns;j++){
    //         printf("%d ",grid_board[i][j]);
    //     }
    //     printf("\n");
    // }
    evaluate_next_grid(grid_board,rows,columns);
    // printf("Evaluated_Grid:\n");
    // for(int i=0;i<rows;i++){
    //     for(int j=0;j<columns;j++){
    //         printf("%d ",grid_board[i][j]);
    //     }
    //     printf("\n");
    // }
    print_next_grid(grid_board,rows,columns);
    return 0;
}