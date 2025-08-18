#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 3

int main() {
    int A[N][N], scalar = 5, i, j;

    // Initialize matrix
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            A[i][j] = i + j;

    double start = omp_get_wtime();

    #pragma omp parallel for private(j) shared(A, scalar)
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            A[i][j] *= scalar;

    double end = omp_get_wtime();

    printf("Matrix-Scalar Multiplication Result:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%d ", A[i][j]);
        printf("\n");
    }

    printf("Time taken: %f seconds\n", end - start);
    return 0;
}
