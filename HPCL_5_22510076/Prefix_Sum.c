#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 8

int main() {
    int arr[N], prefix[N];
    int i;

    // Initialize array
    for (i = 0; i < N; i++)
        arr[i] = i + 1;

    double start = omp_get_wtime();

    prefix[0] = arr[0];
    #pragma omp parallel for
    for (i = 1; i < N; i++)
        prefix[i] = prefix[i - 1] + arr[i];  // This step is sequential by dependency

    double end = omp_get_wtime();

    printf("Prefix Sum Result:\n");
    for (i = 0; i < N; i++)
        printf("%d ", prefix[i]);
    printf("\n");

    printf("Time taken: %f seconds\n", end - start);
    return 0;
}
