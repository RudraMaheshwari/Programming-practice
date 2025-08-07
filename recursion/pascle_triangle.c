#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

void print_pascle_triangle(int number){
    int c;
    for(int row_index=0;row_index<number;row_index++){
        for(int column_index=0;column_index<number-row_index;column_index++){
            printf(" ");
        }
        c = 1;
        for(int num_depth =0;num_depth<=row_index;num_depth++){
            printf("%d",c);
            c= (c*(row_index-num_depth)/(num_depth+1));
        }
        printf("\n");
    }
}

int main() {

    int n;
    scanf("%d",&n);
    
    print_pascle_triangle(n);
    return 0;
}
