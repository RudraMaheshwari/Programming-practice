#include <stdio.h>
#include <stdbool.h>

#define MAX 1000

bool hash[MAX] = { false };

void removeDuplicates(int arr[], int n) {
    int j = 0;

    for (int i = 0; i < n; i++) {
        if (!hash[arr[i]]) {
            hash[arr[i]] = true;
            arr[j++] = arr[i];
        }
    }

    for (int i = 0; i < j; i++) {
        printf("%d ", arr[i]);
    }
}
// void removeDuplicates(int arr[], int n) {
//     int temp[n];
//     int j = 0;

//     for (int i = 0; i < n - 1; i++) {
//         if (arr[i] != arr[i + 1]) {
//             temp[j++] = arr[i];
//         }
//     }
//     temp[j++] = arr[n - 1];

//     for (int i = 0; i < j; i++) {
//         arr[i] = temp[i];
//     }

//     for (int i = 0; i < j; i++) {
//         printf("%d ", arr[i]);
//     }
// }

int main() {
    int arr[] = {1, 2, 2, 3, 4, 4, 5, 6, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    removeDuplicates(arr, n);

    return 0;
}