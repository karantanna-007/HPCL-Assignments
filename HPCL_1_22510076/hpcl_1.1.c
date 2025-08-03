#include <stdio.h>
#include <omp.h>

int main() {
    int n;

    // Ask user for number of threads
    printf("Enter number of threads: ");
    scanf("%d", &n);

    printf("\n--- Sequential Output ---\n");
    for (int i = 0; i < n; i++) {
        printf("Hello, World (Sequential) - %d\n", i);
    }

    printf("\n--- Parallel Output ---\n");

    // Set number of threads
    omp_set_num_threads(n);

    // Print in parallel
    #pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
        printf("Hello, World (Parallel) - from thread %d\n", thread_id);
    }

    return 0;
}
