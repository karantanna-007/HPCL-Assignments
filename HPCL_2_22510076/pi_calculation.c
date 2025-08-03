#include <stdio.h>
#include <stdlib.h> // For atol
#include <omp.h>
#include <windows.h> // Include for Windows-specific timing functions
#include <time.h>    // Although time() isn't used for srand in this specific Pi code,
                     // it's good practice to include it if any time-related functions were
                     // ever to be used or for consistency if other utilities need it.
                     // (For Pi, srand is not directly used in the current version)

static long num_steps = 1000000000; // Default number of steps
double step;

int main(int argc, char *argv[]) {
    double pi;
    LARGE_INTEGER start_time, end_time, frequency; // Variables for Windows timing
    double elapsed_time;

    if (argc == 2) {
        num_steps = atol(argv[1]);
        if (num_steps <= 0) {
            fprintf(stderr, "Number of steps must be a positive integer.\n");
            return 1;
        }
    } else if (argc > 2) {
        fprintf(stderr, "Usage: %s [num_steps]\n", argv[0]);
        return 1;
    }

    step = 1.0 / (double)num_steps;

    // Get number of threads from OMP_NUM_THREADS environment variable or default
    int num_threads = 0;
    #pragma omp parallel
    {
        #pragma omp master
        {
            num_threads = omp_get_num_threads();
        }
    }
    printf("Number of Steps: %ld\n", num_steps);
    printf("Number of Threads: %d\n", num_threads);

    // Get the frequency of the performance counter
    QueryPerformanceFrequency(&frequency);

    // Start timer
    QueryPerformanceCounter(&start_time);

    double sum = 0.0;
    #pragma omp parallel
    {
        int i;
        double x; // x is private to each thread
        // Use reduction clause for sum to avoid race conditions
        #pragma omp for reduction(+:sum)
        for (i = 0; i < num_steps; i++) {
            x = (i + 0.5) * step;
            sum = sum + 4.0 / (1.0 + x * x);
        }
    }

    pi = sum * step;

    // End timer
    QueryPerformanceCounter(&end_time);

    // Calculate elapsed time in seconds
    elapsed_time = (double)(end_time.QuadPart - start_time.QuadPart) / frequency.QuadPart;

    printf("Calculated Pi = %lf\n", pi);
    printf("Time taken for Pi Calculation: %f seconds\n", elapsed_time);

    return 0;
}