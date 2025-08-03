#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <windows.h> // Include for Windows-specific timing functions
#include <time.h>    // Include for time() function (for srand)

// Function to initialize a vector with random values
void initialize_vector(double *vec, int size) {
    for (int i = 0; i < size; i++) {
        vec[i] = (double)rand() / RAND_MAX * 100.0; // Random values between 0 and 100
    }
}

// Function to print a vector (for smaller sizes)
void print_vector(const double *vec, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%.2f", vec[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <vector_size> <scalar_value>\n", argv[0]);
        return 1;
    }

    int vector_size = atoi(argv[1]);
    double scalar_value = atof(argv[2]);

    if (vector_size <= 0) {
        fprintf(stderr, "Vector size must be a positive integer.\n");
        return 1;
    }

    double *vector_A = (double *)malloc(vector_size * sizeof(double));
    double *vector_C = (double *)malloc(vector_size * sizeof(double));

    if (vector_A == NULL || vector_C == NULL) {
        perror("Memory allocation failed");
        return 1;
    }

    // Seed the random number generator
    srand((unsigned int)time(NULL)); // time() requires <time.h>
    initialize_vector(vector_A, vector_size);

    printf("Vector Size: %d\n", vector_size);
    printf("Scalar Value: %.2f\n", scalar_value);

    // Optional: Print original vector for small sizes
    // if (vector_size <= 20) {
    //     printf("Original Vector A: ");
    //     print_vector(vector_A, vector_size);
    // }

    // --- OpenMP Parallel Region ---
    LARGE_INTEGER start_time, end_time, frequency; // Variables for Windows timing
    double elapsed_time;

    // Get number of threads from OMP_NUM_THREADS environment variable or default
    int num_threads = 0;
    #pragma omp parallel
    {
        #pragma omp master
        {
            num_threads = omp_get_num_threads();
        }
    }
    printf("Number of Threads: %d\n", num_threads);

    // Get the frequency of the performance counter
    QueryPerformanceFrequency(&frequency);

    // Start timer
    QueryPerformanceCounter(&start_time);

    #pragma omp parallel for
    for (int i = 0; i < vector_size; i++) {
        vector_C[i] = vector_A[i] + scalar_value;
    }

    // End timer
    QueryPerformanceCounter(&end_time);

    // Calculate elapsed time in seconds
    elapsed_time = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart;

    printf("Time taken for Vector Scalar Addition: %f seconds\n", elapsed_time);

    // Optional: Print result vector for small sizes
    // if (vector_size <= 20) {
    //     printf("Result Vector C: ");
    //     print_vector(vector_C, vector_size);
    // }

    free(vector_A);
    free(vector_C);

    return 0;
}