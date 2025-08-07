#include <stdio.h>
#include <stdlib.h>

int at_most_k(int *array, int array_size, int k) {
    int left = 0, count = 0;
    int *frequency = (int *)calloc(array_size + 1, sizeof(int));
    
    for (int right = 0; right < array_size; right++) {
        if (frequency[array[right]] == 0) {
            k--;
        }
        frequency[array[right]]++;
        
        while (k < 0) {
            frequency[array[left]]--;
            if (frequency[array[left]] == 0) {
                k++;
            }
            left++;
        }
        
        count += (right - left + 1);
    }
    
    free(frequency);
    return count;
}

int count_total_sub_array(int *array, int array_size, int k) {
    return at_most_k(array, array_size, k) - at_most_k(array, array_size, k - 1);
}

int main() {
    int array_size;
    scanf("%d", &array_size);
    int *array = (int *)malloc(array_size * sizeof(int));
    if (!array) {
        return 1;
    }

    for (int i = 0; i < array_size; i++) {
        scanf("%d", &array[i]);
    }

    int k;
    scanf("%d", &k);

    int result = count_total_sub_array(array, array_size, k);
    printf("%d\n", result);

    free(array);
    return 0;
}
