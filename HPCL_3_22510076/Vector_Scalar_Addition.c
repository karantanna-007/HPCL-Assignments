#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

void main() {
    printf("====================================================\n");
    printf("Problem 3: Vector and Scalar Addition\n");
    printf("====================================================\n");
    const int N = 200;
    int vector[N];
    int scalar = 5;
    double start_time, end_time;

    // Initialize the vector
    for (int i = 0; i < N; i++) {
        vector[i] = i;
    }

    // Part i: STATIC schedule
    printf("Part i: STATIC schedule analysis\n");
    int static_chunk_sizes[] = {1, 10, 50, 100};
    for(int i = 0; i < 4; i++) {
        int chunk = static_chunk_sizes[i];
        start_time = omp_get_wtime();
        #pragma omp parallel for schedule(static, chunk)
        for (int j = 0; j < N; j++) {
            vector[j] += scalar;
        }
        end_time = omp_get_wtime();
        printf("  Chunk Size: %d, Runtime: %f seconds\n", chunk, end_time - start_time);
    }
    printf("\n");

    // Part ii: DYNAMIC schedule
    printf("Part ii: DYNAMIC schedule analysis\n");
    int dynamic_chunk_sizes[] = {1, 10, 50};
    for(int i = 0; i < 3; i++) {
        int chunk = dynamic_chunk_sizes[i];
        start_time = omp_get_wtime();
        #pragma omp parallel for schedule(dynamic, chunk)
        for (int j = 0; j < N; j++) {
            vector[j] += scalar;
        }
        end_time = omp_get_wtime();
        printf("  Chunk Size: %d, Runtime: %f seconds\n", chunk, end_time - start_time);
    }
    printf("\n");
    
    // Part iii: nowait clause demonstration
    printf("Part iii: nowait clause demonstration\n");
    printf("Performing two independent parallel loops without a barrier in between.\n");
    
    int result_vector[N];
    int vector_b[N];
    int scalar_b = 10;

    #pragma omp parallel
    {
        // First loop: vector-scalar addition
        // 'nowait' tells the threads they don't need to wait for the other threads to finish this loop
        #pragma omp for nowait
        for (int i = 0; i < N; i++) {
            result_vector[i] = vector[i] + scalar;
        }

        // Second loop: vector-scalar addition on a different vector
        // This loop can start immediately without waiting for the first loop to finish
        #pragma omp for
        for (int i = 0; i < N; i++) {
            vector_b[i] = vector[i] + scalar_b;
        }
    }
    printf("Two parallel loops have completed. The 'nowait' clause allowed the second loop to begin before the first loop was fully synchronized.\n");
    printf("====================================================\n\n");
}