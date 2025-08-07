#include<stdio.h>
#include<stdlib.h>

void spiral_matrix(int two_d_array[10][10], int rows,int columns){
    int row_start=0, col_start=0,row_end = rows-1, col_end=columns-1, first =1, index;
    printf("[");
    while(row_start <= row_end && col_start <= col_end){
        for(index = col_start; index <= col_end;index++){
            if(!first){
                printf(" ");
            }
            printf("%d",two_d_array[row_start][index]);
            first=0;
        }
        row_start++;
        for(index = row_start; index <= row_end;index++){
            if(!first){
                printf(" ");
            }
            printf("%d",two_d_array[index][col_end]);
            first=0;
        }
        col_end--;
        if(row_start <= row_end){
            for(index = col_end; index >= col_start;index--){
                if(!first){
                    printf(" ");
                }
                printf("%d",two_d_array[row_end][index]);
                first=0;
            }
            row_end--;
        }
        if(col_start <= col_end){
            for(index = row_end; index >= row_start;index--){
                if(!first){
                    printf(" ");
                }
                printf("%d",two_d_array[index][col_start]);
                first=0;
            }
            col_start++;
        }
    }
    printf("]\n");
}

void parse_input_array(char *input_array, int *rows, int *columns, int two_d_array[10][10]){
    *rows =0;
    *columns =0;
    int row=0,column =0;
    const char *pointer =input_array;
    if(*pointer == '['){
        pointer++;
    }
    while(*pointer == ' '){
        pointer++;
    }
    while(*pointer){
        if(*pointer == '['){
            column =0;
            pointer++;
            while(*pointer != ']' && *pointer){
                if((*pointer >='0' && *pointer <= '9') || *pointer == '-'){
                    int number =0;
                    int is_negative = 1;
                    if(*pointer == '-'){
                        is_negative =-1;
                        pointer++;
                    }
                    while(*pointer >='0' && *pointer <= '9'){
                        number =number * 10 + (*pointer -'0');
                        pointer++;
                    }
                    two_d_array[row][column++] = number * is_negative;
                } else{
                    pointer++;
                }
            }
            row++;
            if(*pointer == ']'){
                pointer++;
            }
        }else{
            pointer++;
        }
    }
    *rows = row;
    *columns = column;
}

int main(){
    char *input_array = (char *)malloc(1024 * sizeof(char));
    if(!input_array){
        return 1;
    }
    scanf("%[^\n]s", input_array);
    getchar();
    int rows,columns;
    int two_d_array[10][10];
    parse_input_array(input_array, &rows, &columns, two_d_array);
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            printf("%d ", two_d_array[i][j]);
        }
        printf("\n");
    }

    spiral_matrix(two_d_array,rows,columns);
    free(input_array);
    return 0;
}