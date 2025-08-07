#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int calculate_GCD(int *number_1,int *number_2){
    int result;
    if(*number_2 == 0){
        return *number_1;
    } else{
        result =(*number_1) % (*number_2);
        if (result == 0){
            return *number_2;
        }
    }
    return calculate_GCD(number_2,&result);
    // if(*number_1 == 0){
    //     return *number_2;
    // }
    // if(*number_2 == 0){
    //     return *number_1;
    // }
    // if(*number_1 > *number_2){
    //     calculate_GCD(number_1,(*number_1) % (*number_2));
    // } else {
    //     calculate_GCD(number_2,(*number_1) % (*number_2))
}

int main() {
    int number_1,number_2;
    scanf("%d %d",&number_1,&number_2);
    int result = calculate_GCD(&number_1,&number_2);
    printf("%d",result);
    return 0;
}
