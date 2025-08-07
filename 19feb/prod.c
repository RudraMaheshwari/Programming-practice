#include<stdio.h>
#include<stdlib.h>

void swap(int *a,int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *array,int array_size){
    for(int i=0;i<array_size;i++){
        for(int j = 0;j<array_size-1-i; j++){
            if(array[j]>array[j+1]){
                swap(&array[j],&array[j+1]);
            }
        }
    }
}

int main(){
    int array_size,target,count=0;
    scanf("%d",&array_size);
    scanf("%d",&target);
    int *array = (int *)malloc(array_size * sizeof(int));
    for(int i =0;i<array_size;i++){
        scanf("%d",&array[i]);
    }
    printf("\n");
    bubble_sort(array,array_size);
    for(int i =0;i<array_size;i++){
        printf("%d ",array[i]);
    }
    printf("\n");
    for(int i =0;i<array_size-1;i++){
        if(i>0 && array[i] == array[i-1]){
            continue;
        }
        for(int j = i+1;j<array_size;j++){
            if(j>i+1 && array[j] == array[j-1]){
                continue;
            }
            if(array[i] * array[j] == target){
                printf("%d %d \n",array[i],array[j]);
                count++;
            }
        }
    }
    printf("Total Pairs are : %d",count);
    free(array);
    return 0;
}