#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 3  // Size of the matrix

int main() {
    int A[N][N], B[N][N], C[N][N] = {0};
    int i, j, k;

    // Initialize matrices
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i * j;
        }

    double start = omp_get_wtime();

    #pragma omp parallel for private(j, k) shared(A, B, C)
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            for (k = 0; k < N; k++)
                C[i][j] += A[i][k] * B[k][j];

    double end = omp_get_wtime();

    printf("Matrix-Matrix Multiplication Result:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%d ", C[i][j]);
        printf("\n");
    }

    printf("Time taken: %f seconds\n", end - start);
    return 0;
}
