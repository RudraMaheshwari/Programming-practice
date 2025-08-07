#include<stdio.h>
#include<stdlib.h>

void print_array(int *array,int size,int outer_flag){
    int comma_flag =0;
    if(outer_flag == 0)
    {
        printf("[");
    }
    else
    {
        printf(", [");
    }
    for(int index=0;index<size;index++){
        
        if(comma_flag){
            printf(",");
        }
        printf("%d ",array[index]);
        comma_flag =1;
    }
    printf("]");

}

void generate_subsets(int *array,int *subsets, int size,int start,int subset_size){
    if(subset_size == 0){
        print_array(subsets,subset_size,0);
    }
    else{
        print_array(subsets,subset_size,1);
    }
    for(int index = start;index<size;index++){
        subsets[subset_size] = array[index];
        generate_subsets(array,subsets,size, index+1,subset_size+1);
    }
}

void create_subsets(int *array, int size){
    int *subsets = (int *)malloc(104 * sizeof(int));
    if(!subsets){
        return;
    }
    generate_subsets(array,subsets,size,0,0);
    free(subsets);
}
int main() {
    char *input = (char *)malloc(sizeof(char));
    if(!input){
        return 1;
    }
    scanf("%[^\n]s",input);
    int *integer_array = (int *)malloc(104 * sizeof(int));
    if(!integer_array){
        free(input);
        return 1;
    }
    int index =0,array_index=0;
    while(input[index] != '\0'){
        if((input[index] >= '0' && input[index]<= '9') || input[index] == '-'){
            int number =0,is_negative =1;
            if(input[index] == '-'){
                is_negative = -1;
                index++;
            }
            while(input[index] >= '0' && input[index]<= '9'){
                number = number * 10 + (input[index]-'0');
                index++;
            }
            integer_array[array_index++] = number * is_negative;
        }
        else{
            index++;
        }
    }
    printf("[");
    create_subsets(integer_array,array_index);
    printf("]");
    free(input);
    free(integer_array);
    return 0;
}
