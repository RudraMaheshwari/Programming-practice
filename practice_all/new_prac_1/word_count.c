#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
 
void countFrequency(char *str){
    int freq[52] = {0};
    int length = strlen(str);
    for(int i = 0; i < length; i++){
        char ch = str[i];
        if(ch >= 'a' && ch <= 'z'){
            freq[ch - 'a']++;
        } if(ch >= 'A' && ch <= 'Z'){
            freq[ch - 'A'+26]++;
        }
    }
    printf("{");
    int first = 1;
    for(int i =0;i<26;i++){
        if(freq[i] >0){
            if(!first){
                printf(", ");
            }
            printf("%c:%d",i+'a',freq[i]);
            first =0;
        }
    } 

    for (int i = 0; i < 26; i++) {
        if (freq[i + 26] > 0) {
            if (!first) {
                printf(", ");
            }
            printf("%c:%d", i + 'A', freq[i + 26]);
            first = 0;
        }
    } 
    printf("}\n");
}
 
int main() {
    char *str = (char*)malloc(100000*sizeof(char));
    fgets(str,100000,stdin);
    str[strcspn(str,"\n")] = '\0';
    countFrequency(str);   
    return 0;
}