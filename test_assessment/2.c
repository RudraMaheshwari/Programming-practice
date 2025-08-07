#include <stdio.h>
#include <string.h>
#include <stdlib.h>
 
int main() {
    int size;
    scanf("%d", &size);
    char **arr = (char **)malloc(size * sizeof(char *));
    for (int i = 0; i < size; i++) {
        arr[i] = (char *)malloc(100 * sizeof(char));
        scanf("%s", arr[i]);
    }
 
    int max_ans = 0;
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            int ch[26] = {0};
            int duplicate = 0;
            for(int k = 0;k<strlen(arr[i]);i++){
                ch[arr[i][k] -'a'] = 1;
            }
            for(int k = 0;k<strlen(arr[j]);i++){
                if(ch[arr[j][k] -'a'] == 1){
                    duplicate  = 1;
                    break;
                }
            }
            if(duplicate  == 0)
            {
                int product = strlen(arr[i]) * strlen(arr[j]);
                if (product > max_ans) {
                    max_ans = product;
                }
            }
        }
    }
 
    printf("%d\n", max_ans);
    return 0;
}