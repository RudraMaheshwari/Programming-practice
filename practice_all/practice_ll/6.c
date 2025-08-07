#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int calculate_GCD(int *input_1,int *input_2){
    int result;
    if(*input_2 == 0){
        return *input_1;
    } else{
        result =(*input_1) % (*input_2);
        if (result == 0){
            return *input_2;
        }
    }
    return calculate_GCD(input_2,&result);
}

int main() {
    int input_1,input_2;
    scanf("%d %d",&input_1,&input_2);
    int result = calculate_GCD(&input_1,&input_2);
    printf("%d",result);
    return 0;
}