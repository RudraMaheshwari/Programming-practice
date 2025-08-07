#include<stdio.h>
#include<stdlib.h>

void swap(int *first_element, int *second_variable){
    int temporary_element;
    temporary_element=*first_element;
    *first_element=*second_variable;
    *second_variable=temporary_element;
}

void display_matrix(int **matrix, int array_size){
    int row_index, column_index;
    for( row_index=0; row_index < array_size; row_index++){
        for(column_index=0;column_index< array_size;column_index++){
            printf("%d ", matrix[row_index][column_index]);
        }
        printf("\n");
    }
}

int main(){
    int array_size, row_index, column_index, choice, steps;
    printf("Enter the size of array [size * size]:\n");
    scanf("%d", &array_size);
    int **matrix = (int **)malloc(array_size * sizeof(int *));
    for (int index=0;index<array_size;index++)
    {
        matrix[index]=(int *)malloc(array_size * sizeof(int));
    }
    printf("Enter Array Elements:\n");
    for( row_index=0; row_index < array_size; row_index++){
        for(column_index=0;column_index< array_size;column_index++){
            scanf("%d", &matrix[row_index][column_index]);
        }
    }

    printf("2D Array is: \n");
    display_matrix(matrix,array_size);
     //transpose
    // for(int row_index=0; row_index < array_size; row_index++){
    //     for(int column_index=row_index+1;column_index< array_size;column_index++){
    //         swap(&matrix[row_index][column_index],&matrix[column_index][row_index]);
    //     }
    // }
    //reverse for clockwise
    // printf("new array:\n");
    // for(int row_index=0; row_index < array_size; row_index++){
    //     for(int column_index=0;column_index< array_size/2;column_index++){
    //         swap(&matrix[row_index][column_index],&matrix[row_index][array_size - 1 - column_index]);
    //     }
    // }
    // display_matrix(matrix,array_size);
    //reverse for anti-clockwise
    // for(int row_index=0; row_index < array_size; row_index++){
    //     for(int column_index=0 , k = array_size -1 ;column_index< k;column_index++,k--){
    //         swap(&matrix[col][ro],&matrix[k][ro]);
    //     }
    // }
    //flip row wise
    // printf("new array:\n");
    // for(int row_index=0; row_index < array_size; row_index++){
    //     for(int column_index=0 , k = array_size -1 ;column_index< k;column_index++,k--){
    //         swap(&matrix[row_index][column_index],&matrix[row_index][k]);
    //     }
    // }
    // display_matrix(matrix,array_size);
    //flip column wise
    // for(int column_index=0 ;column_index< array_size;column_index++){
    //     for(int row_index=0, k=array_size-1; row_index < k; row_index++,k-- ){
    //         swap(&matrix[row_index][column_index],&matrix[k][column_index]);
    //     }
    // }
    // printf("new array:\n");
    // display_matrix(matrix,array_size);

    // for(int row_index=0; row_index < array_size; row_index++){
    //     for(int i=0;i<1;i++){
    //         int first_ele = matrix[row_index][0];
    //         for(int column_index=0;column_index< array_size -1;column_index++){
    //             matrix[row_index][column_index] = matrix[row_index][column_index +1];
    //         }
    //         matrix[row_index][array_size-1]=first_ele;
    //     }
    // }

    
    display_matrix(matrix,array_size);
    return 0;
}