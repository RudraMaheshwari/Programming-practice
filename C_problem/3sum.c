#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int is_digit(char ch){
    return (ch >= '0' && ch <= '9');
}

void bubble_sort(int *array, int size){
    for(int i=0;i<size-1;i++){
        for(int j=0;j<size-i-1;j++){
            if(array[j]>array[j+1]){
                int temp = array[j];
                array[j]=array[j+1];
                array[j+1]=temp;
            }
        }
    }
}

void three_sum(int *array, int size){
    
    printf("[");
    int found=0;
    for(int index =0;index<size-2;index++){
        if(index >0 && array[index]==array[index-1]){
            continue;
        }
        int left_pointer= index+1, right_pointer=size-1;
        while(left_pointer< right_pointer){
            int sum= array[index] + array[left_pointer] + array[right_pointer];
            
            if(sum == 0){
                if(found){
                    printf(",");
                }
                printf("[%d %d %d]",array[index],array[left_pointer],array[right_pointer]);
                found=1;
                
                while(left_pointer< right_pointer && array[left_pointer] == array[left_pointer+1]){
                    left_pointer++;
                }
                while(left_pointer< right_pointer && array[right_pointer] == array[right_pointer -1]){
                    right_pointer--;
                }
                
                left_pointer++;
                right_pointer--;
            }
            else if (sum<0){
                left_pointer++;
            } else{
                right_pointer--;
            }
        }
    }
    printf("]\n");
}

int main() {
    char *input_array = (char *)malloc (1024 * sizeof(char));
    if(!input_array){
        return 1;
    }
    
    fgets(input_array, 1024, stdin);
    int integer_array[3000];
    int index=0, int_array_index=0, number=0, is_negative =0;
    
    while(input_array[index]!='\0'){
        if((input_array[index]>='0' && input_array[index]<='9') || input_array[index] == '-'){
            int number =0;
            int is_negative = 1;
            if(input_array[index] == '-'){
                is_negative = -1;
                index++;
            }
            while(input_array[index]>='0' && input_array[index]<='9'){
                number = number * 10 + (input_array[index]-'0');
                index++;
            }
            integer_array[int_array_index]=number * is_negative;
            int_array_index++;
        }
        index++;
    }
    for(int i=0 ;i< int_array_index; i++ ){
        printf("%d ",integer_array[i]);
    }
    printf("\n");
    bubble_sort(integer_array,int_array_index);
    
    three_sum(integer_array, int_array_index);
    
    free(input_array);
    
    return 0;
}