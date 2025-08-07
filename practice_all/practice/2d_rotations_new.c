#include<stdio.h>
#include<stdlib.h>

void display_matrix(int **array, int size){
    for(int i=0;i<size;i++){
        for(int j=0;j<size;j++){
            printf("%d ",array[i][j]);
        }
        printf("\n");
    }
}

void swap(int *a, int *b){
    int temp =*a;
    *a=*b;
    *b=temp;
}

void transpose(int **array, int size){
    for(int i=0;i<size;i++){
        for(int j= i+1;j<size;j++){
            swap(&array[i][j], &array[j][i]);
        }
    }
}

void m90_clock(int **array,int size){
    transpose(array,size);
    for(int i=0;i<size;i++){
        for(int j=0;j<size/2;j++){
            swap(&array[i][j],&array[i][size-1-j]);
        }
    }
}

void m90_anticlock(int **array, int size){
    transpose(array,size);
    for(int i=0;i<size;i++){
        for(int j=0,k=size-1;j<k;j++,k--){
            swap(&array[j][i],&array[k][i]);
        }
    }
}

void row_flip(int **array, int size){
    for(int i=0;i<size;i++){
        for(int j=0,k=size-1;j<k;j++,k--){
            swap(&array[i][j],&array[i][k]);
        }
    }
}

void col_flip(int **array, int size){
    for(int j=0;j<size;j++){
        for(int i=0,k=size-1;i<k;i++,k--){
            swap(&array[i][j],&array[k][j]);
        }
    }
}

void row_wise_left(int **array,int size, int steps){
    steps %= size;
    for(int i=0;i<size;i++){
        for(int t=0;t<steps;t++){
            int first = array[i][0];
            for(int j=0;j<size-1;j++){
                array[i][j] = array[i][j+1];
            }
            array[i][size-1]=first;
        }
    }
}

void row_wise_right(int **array,int size, int steps){
    steps %= size;
    for(int i=0;i<size;i++){
        for(int t=0;t<steps;t++){
            int last = array[i][size-1];
            for(int j= size-1;j > 0 ;j--){
                array[i][j] = array[i][j-1];
            }
            array[i][0]=last;
        }
    }
}

void column_wise_up(int **array,int size, int steps){
    steps %= size;
    for(int j=0;j<size;j++){
        for(int t=0;t<steps;t++){
            int first = array[0][j];
            for(int i=0;i<size-1;i++){
                array[i][j] = array[i+1][j];
            }
            array[size-1][j]=first;
        }
    }
}

void column_wise_down(int **array,int size, int steps){
    steps %= size;
    for(int j=0;j<size;j++){
        for(int t=0;t<steps;t++){
            int last = array[size-1][j];
            for(int i=size-1;i>0;i--){
                array[i][j] = array[i-1][j];
            }
            array[0][j]=last;
        }
    }
}

int diagonal_sum(int **array, int size){
    int sum =0;
    for(int i=0;i<size;i++){
        if(i == size -1 - i){
            sum += array[i][i];
        }
        else{
            sum += (array[i][i] + array[i][size-1-i]);
        }
    }
    return sum;
}

int main(){
    int size, choice,steps, sum;
    printf("Enter size of array:\n");
    scanf("%d",&size);
    int **array =(int **)malloc(size *sizeof(int *));
    for(int i =0;i<size;i++){
        array[i] = (int *)malloc(size * sizeof(int));
    }
    if(!array){
        return 1;
    }
    printf("Enter Array Elements:\n");
    for(int i=0;i<size;i++){
        for(int j=0;j<size;j++){
            scanf("%d",&array[i][j]);
        }
    }
    printf("2d Array is:\n");
    display_matrix(array,size);
    while(1){
        printf("Array programs:\n");
        printf("1.Transpose\n");
        printf("2.90 clock\n");
        printf("3.90 anticlock\n");
        printf("4.flip row wise\n");
        printf("5.flip columns wise\n");
        printf("6.row wise left\n");
        printf("7.row wise right\n");
        printf("8.column wise up\n");
        printf("9.column wise down\n");
        printf("10. diagonal sum.\n");
        printf("11. Exit.\n");
        printf("Enter Your choice:\n");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
        transpose(array,size);
        display_matrix(array,size);
        break;
        case 2:
        m90_clock(array,size);
        display_matrix(array,size);
        break;
        case 3:
        m90_anticlock(array,size);
        display_matrix(array,size);
        break;
        case 4:
        row_flip(array,size);
        display_matrix(array,size);
        break;
        case 5:
        col_flip(array,size);
        display_matrix(array,size);
        break;
        case 6:
        printf("Enter no of steps you want to rotate:\n");
        scanf("%d",&steps);
        row_wise_left(array,size,steps);
        display_matrix(array,size);
        break;
        case 7:
        printf("Enter no of steps you want to rotate:\n");
        scanf("%d",&steps);
        row_wise_right(array,size,steps);
        display_matrix(array,size);
        break;
        case 8:
        printf("Enter no of steps you want to rotate:\n");
        scanf("%d",&steps);
        column_wise_up(array,size,steps);
        display_matrix(array,size);
        break;
        case 9:
        printf("Enter no of steps you want to rotate:\n");
        scanf("%d",&steps);
        column_wise_down(array,size,steps);
        display_matrix(array,size);
        break;
        case 10:
        sum = diagonal_sum(array,size);
        printf("diagonal sum is : %d \n",sum);
        break;
        case 11:
        for(int i=0;i<size;i++){
            free(array[i]);
        }
        free(array);
        printf("Program Exited.\n");
        return 0;
        default: 
        printf("Invalid Choice.\n");
        break;
        }
    }
    return 0;
}