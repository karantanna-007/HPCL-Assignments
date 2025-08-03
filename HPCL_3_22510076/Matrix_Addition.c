#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void main() {
    printf("====================================================\n");
    printf("Problem 2: 2D Matrix Addition\n");
    printf("====================================================\n");
    int sizes[] = {250, 500, 750, 1000, 2000};
    int num_threads[] = {1, 2, 4, 8};

    for (int s = 0; s < 5; s++) {
        int N = sizes[s];
        printf("Matrix size: %d x %d\n", N, N);

        // Allocate memory for matrices
        double *A = (double*)malloc(N * N * sizeof(double));
        double *B = (double*)malloc(N * N * sizeof(double));
        double *C = (double*)malloc(N * N * sizeof(double));

        // Initialize matrices
        for (int i = 0; i < N * N; i++) {
            A[i] = (double)rand() / RAND_MAX;
            B[i] = (double)rand() / RAND_MAX;
        }

        for (int t = 0; t < 4; t++) {
            int threads = num_threads[t];
            omp_set_num_threads(threads);

            double start_time = omp_get_wtime();
            // Parallelize matrix addition using OpenMP
            #pragma omp parallel for
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    C[i * N + j] = A[i * N + j] + B[i * N + j];
                }
            }
            double end_time = omp_get_wtime();

            printf("  Threads: %d, Runtime: %f seconds\n", threads, end_time - start_time);
        }

        free(A);
        free(B);
        free(C);
        printf("\n");
    }
    printf("====================================================\n\n");
}