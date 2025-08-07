#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

void print_subsequence(int *array, int size){
    for(int index =0;index < size;index++){
        printf("%d ",array[index]);
    }
    printf("\n");
}

void generate_subsequence(int array[], int array_size, int subsequence_array[], int start_index, int subseq_size, int subsequence_length){
    if(subseq_size == subsequence_length){
        print_subsequence(subsequence_array, subseq_size);
        
    }
    for(int index = start_index; index < array_size; index++){
        subsequence_array[subseq_size] = array[index];
        generate_subsequence(array,array_size,subsequence_array,index+1,subseq_size+1,subsequence_length);
    }
}

void create_subsequence(int array[], int array_size, int subsequence_length){
    // int *subsequence_array = (int *)malloc(subsequence_length *sizeof(int));
    //  if(subsequence_array == NULL){
    //     printf("Memory allocation failed");
    //     return ;
    // }
    int subsequence_array[subsequence_length];
    generate_subsequence(array,array_size,subsequence_array,0,0,subsequence_length);
    // free(subsequence_array);
}

int main() {
    int subsequence_length, input_number;
    // int *integer_array =(int *)malloc(16 * sizeof(int));
    
    // if(integer_array == NULL){
    //     printf("Memory allocation failed");
    //     return 1;
    // }
    scanf("%d %d",&subsequence_length,&input_number);
    int integer_array[input_number];
    for(int index = 0;index <input_number;index++){
        integer_array[index] = index+1;
    }
    // for(int index = 0;index <input_number;index++){
    //     printf("%d ",integer_array[index]);
    // }
    create_subsequence(integer_array,input_number,subsequence_length);
    // free(integer_array);
    return 0;
}
