#include<stdio.h>
#include<stdlib.h>

int main(){
    int array_size,target;
    scanf("%d",&array_size);
    scanf("%d",&target);
    int *array = (int *)malloc(array_size * sizeof(int));
    if(!array){
        return 1;
    }
    for(int i =0;i<array_size;i++){
        scanf("%d",&array[i]);
    }
    for(int i =0;i<array_size -1;i++){
        for(int j =i+1;j<array_size;j++){
            if(array[i] * array[j] == target){
                printf("%d %d\n",array[i],array[j]);
            }
        }
    }
    return 0;
}