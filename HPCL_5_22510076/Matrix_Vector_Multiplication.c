#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 3

int main() {
    int A[N][N], V[N], R[N] = {0};
    int i, j;

    // Initialize matrix and vector
    for (i = 0; i < N; i++) {
        V[i] = i + 1;
        for (j = 0; j < N; j++)
            A[i][j] = i + j;
    }

    double start = omp_get_wtime();

    #pragma omp parallel for private(j) shared(A, V, R)
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            R[i] += A[i][j] * V[j];

    double end = omp_get_wtime();

    printf("Matrix-Vector Multiplication Result:\n");
    for (i = 0; i < N; i++)
        printf("%d ", R[i]);
    printf("\n");

    printf("Time taken: %f seconds\n", end - start);
    return 0;
}
