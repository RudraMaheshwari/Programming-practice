#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main() {
    char *input_array = (char *)malloc(10000 * sizeof(char));
    if(!input_array){
        return 1;
    }
    scanf("%[^\n]s",input_array);
    int *integer_array = (int *)malloc(10000 * sizeof(int));
    int index =0, array_index= 0;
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
            integer_array[array_index]=number * is_negative;
            array_index++;
        }
        index++;
    }
    
    for(int index =0;index<array_index;index ++){
        printf("%d ", integer_array[index]);
    }
    free(integer_array);
    free(input_array);
    return 0;
}
