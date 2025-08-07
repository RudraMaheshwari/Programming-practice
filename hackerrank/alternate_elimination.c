#include<stdio.h>
#include<stdbool.h>

int alternate_elimination(int input){
    if(input==1){
        return 1;
    }
    else{
        return 2*(input/2+1 - alternate_elimination(input/2) );
    }
}

int main(){
    int input;
    scanf("%d",&input);
    int result= alternate_elimination(input);
    printf("%d",result);
    return 0;
}