#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char ch[100];
    int count;
} map;

int map_search(map m[], char *ch, int map_size) {
    for (int i = 0; i < map_size; i++) {
        if (strcmp(m[i].ch, ch) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char *input_string = (char *)malloc(1024 * sizeof(char));
    if (!input_string) {
        return 1;
    }
    scanf("%[^\n]s", input_string);
    printf("Input String is: %s\n", input_string);

    map m[256] = {0};
    int map_size = 0;

    for (int i = 0; input_string[i] != '\0'; i++) {
        char ch[2] = {input_string[i], '\0'};
        int index = map_search(m, ch, map_size);
        if (index == -1) {
            strcpy(m[map_size].ch, ch);
            m[map_size].count = 1;
            map_size++;
        } else {
            m[index].count++;
        }
    }

    for (int i = 0; i < map_size; i++) {
        printf("Character: %s, Count: %d\n", m[i].ch, m[i].count);
    }

    free(input_string);
    return 0;
}