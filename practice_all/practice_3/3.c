#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char source[100];
    char destination[100];
} hash_map;

int map_search(hash_map *map, char *source, char *destination, int map_size) {
    for (int index = 0; index < map_size; index++) {
        if ((strcmp(map[index].source, source) == 0) && (strcmp(map[index].destination, destination) == 0)) {
            return index;
        }
    }
    return -1;
}

int main() {
    char *input_string = (char *)malloc(100000 * sizeof(char));
    if (!input_string) {
        return 1;
    }
    scanf("%[^\n]s", input_string);
    getchar();
    hash_map *map = (hash_map *)malloc(10000 * sizeof(hash_map));
    if (!map) {
        free(input_string);
        return 1;
    }
    char source[100], destination[100];
    int source_index = 0, destination_index = 0, index = 0, parse_arrow = 0, map_size = 0;

    while (input_string[index] != '\0') {
        if (input_string[index] == '-' && input_string[index + 1] == '>') {
            parse_arrow = 1;
            index += 2;
        } else if (input_string[index] == ' ') {
            source[source_index] = '\0';
            destination[destination_index] = '\0';
            int map_index = map_search(map, source, destination, map_size);
            if (map_index == -1) {
                strcpy(map[map_size].source, source);
                strcpy(map[map_size].destination, destination);
                map_size++;
            }
            source_index = 0;
            destination_index = 0;
            parse_arrow = 0;
            index++;
        } else {
            if (parse_arrow) {
                destination[destination_index++] = input_string[index];
            } else {
                source[source_index++] = input_string[index];
            }
        }
        index++;
    }

    // Handle the last pair
    if (source_index > 0 && destination_index > 0) {
        source[source_index] = '\0';
        destination[destination_index] = '\0';
        int map_index = map_search(map, source, destination, map_size);
        if (map_index == -1) {
            strcpy(map[map_size].source, source);
            strcpy(map[map_size].destination, destination);
            map_size++;
        }
    }

    for (int i = 0; i < map_size; i++) {
        printf("%s: %s\n", map[i].source, map[i].destination);
    }

    free(input_string);
    free(map);
    return 0;
}