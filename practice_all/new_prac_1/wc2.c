#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void countFrequency(char *str) {
    int freq[52] = {0}; // First 26 for lowercase, next 26 for uppercase
    int length = strlen(str);

    for (int i = 0; i < length; i++) {
        char ch = str[i];
        if (ch >= 'a' && ch <= 'z') {
            freq[ch - 'a']++; // Index 0 to 25 for lowercase
        } else if (ch >= 'A' && ch <= 'Z') {
            freq[ch - 'A' + 26]++; // Index 26 to 51 for uppercase
        }
    }

    printf("{");
    int first = 1;
    
    // Print lowercase letters
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            if (!first) {
                printf(", ");
            }
            printf("%c:%d", i + 'a', freq[i]);
            first = 0;
        }
    }

    // Print uppercase letters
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
    char *str = (char*)malloc(100000 * sizeof(char));
    if (str == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    fgets(str, 100000, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character at the end, if present

    countFrequency(str);

    free(str); // Don't forget to free the memory
    return 0;
}
