#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// A simple bubble sort function to sort in ascending order
void bubbleSortAsc(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// A simple bubble sort function to sort in descending order
void bubbleSortDesc(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    printf("====================================================\n");
    printf("Problem 1: Minimum Scalar Product\n");
    printf("====================================================\n");
    int n = 10;
    int a[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int b[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    long long dot_product = 0;

    printf("Original Vector A: ");
    for(int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\nOriginal Vector B: ");
    for(int i = 0; i < n; i++) printf("%d ", b[i]);
    printf("\n\n");

    // To find the minimum scalar product, we sort one vector in ascending
    // order and the other in descending order.
    bubbleSortAsc(a, n);
    bubbleSortDesc(b, n);

    printf("Sorted Vector A (Ascending): ");
    for(int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\nSorted Vector B (Descending): ");
    for(int i = 0; i < n; i++) printf("%d ", b[i]);
    printf("\n\n");

    // Use OpenMP to parallelize the dot product calculation.
    // The reduction clause safely combines the partial sums from each thread.
    #pragma omp parallel for reduction(+:dot_product)
    for (int i = 0; i < n; i++) {
        dot_product += (long long)a[i] * b[i];
    }

    printf("Minimum Scalar Product: %lld\n", dot_product);
    printf("====================================================\n\n");

    return 0;
}