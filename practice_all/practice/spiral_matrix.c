#include<stdio.h>
#include<stdlib.h>

void spiral_matrix(int two_d_array[10][10], int rows, int columns){
    int row_start =0, column_start=0,columns_end = columns-1,row_end = rows-1,first=1;
    printf("[");
    while(row_start<=row_end && column_start<=columns_end){
        for(int index = column_start;index <= columns_end; index++){
            if(!first){
                printf(" ");
            }
            printf("%d", two_d_array[row_start][index]);
            first =0;
        }
        row_start++;
        for(int index = row_start;index <= row_end; index++){
            if(!first){
                printf(" ");
            }
            printf("%d", two_d_array[index][columns_end]);
            first =0;
        }
        columns_end--;
        if(row_start<=row_end){
            for(int index = columns_end;index >= column_start; index--){
                if(!first){
                    printf(" ");
                }
                printf("%d", two_d_array[row_end][index]);
                first =0;
            }
            row_end--;
        }
        if(column_start<=columns_end){
            for(int index = row_end;index >= row_start; index--){
                if(!first){
                    printf(" ");
                }
                printf("%d", two_d_array[index][column_start]);
                first =0;
            }
            column_start++;
        }
    }
    printf("]\n");
}

void parse_input_string(char *input_string, int *rows,int *columns, int two_d_array[10][10]){
    int row=0,column =0;
    *rows =0, *columns =0;
    const char *pointer = input_string;
    if(*pointer == '['){
        pointer++;
    }
    while(*pointer){
        if(*pointer == '['){
            column =0;
            pointer++;
            while(*pointer != ']' && *pointer){
                if((*pointer >='0' && *pointer<='9') || *pointer == '-'){
                    int number =0;
                    int is_negative =1;
                    if(*pointer == '-'){
                        is_negative = -1;
                        pointer++;
                    }
                    while(*pointer >='0' && *pointer<='9'){
                        number = number*10+ (*pointer-'0');
                        pointer++;
                    }
                    two_d_array[row][column++]=number*is_negative;
                }else{
                    pointer++;
                }
            }
            row++;
            if(*pointer ==']'){
                pointer++;
            }
        } else{
            pointer++;
        }
    }
    *rows = row;
    *columns =column;
}

int main(){
    char *input_string= (char *)malloc(1024 *sizeof(char));
    if(!input_string){
        return 1;
    }
    scanf("%[^\n]s",input_string);
    getchar();
    int rows,columns;
    int two_d_array[10][10];
    parse_input_string(input_string,&rows,&columns,two_d_array);
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            printf("%d ", two_d_array[i][j]);
        }
        printf("\n");
    }

    spiral_matrix(two_d_array,rows,columns);
    free(input_string);
    return 0;
}