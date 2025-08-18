// prod_cons_sentinel.c
// Compile: gcc -fopenmp prod_cons_sentinel.c -o prod_cons_sentinel.exe
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>   // Sleep()
#include <omp.h>

#define BUFFER_SIZE 8
#define ITEMS_PER_PRODUCER 20
#define SENTINEL -1 // Special value to tell consumers to stop

int buffer[BUFFER_SIZE];
int in = 0;      // next write index
int out = 0;     // next read index
int count_items = 0; // number of items in buffer

omp_lock_t buf_lock; // protects buffer, in, out, count_items

void put_item(int item) {
    int placed = 0;
    while (!placed) {
        omp_set_lock(&buf_lock);
        if (count_items < BUFFER_SIZE) {
            buffer[in] = item;
            in = (in + 1) % BUFFER_SIZE;
            #pragma omp atomic
            count_items++;
            placed = 1;
        }
        omp_unset_lock(&buf_lock);
        if (!placed) Sleep(1); // Buffer full → wait a bit
    }
}

int get_item() {
    int got = 0, item = 0;
    while (!got) {
        omp_set_lock(&buf_lock);
        if (count_items > 0) {
            item = buffer[out];
            out = (out + 1) % BUFFER_SIZE;
            #pragma omp atomic
            count_items--;
            got = 1;
        }
        omp_unset_lock(&buf_lock);
        if (!got) Sleep(1); // Buffer empty → wait a bit
    }
    return item;
}

int main(int argc, char *argv[]) {
    int n_producers = 2;
    int n_consumers = 3;

    if (argc >= 3) {
        n_producers = atoi(argv[1]);
        n_consumers = atoi(argv[2]);
    }

    omp_init_lock(&buf_lock);

    #pragma omp parallel num_threads(n_producers + n_consumers)
    {
        int tid = omp_get_thread_num();

        if (tid < n_producers) {
            // Producer
            int pid = tid;
            for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {
                int item = pid * 100 + i;
                put_item(item);
                #pragma omp critical
                printf("[Producer %d] Produced %d\n", pid, item);
                Sleep(1); // Simulate production time
            }

            // After producing all items, put one sentinel per consumer (only from first producer thread)
            if (pid == 0) {
                for (int c = 0; c < n_consumers; c++) {
                    put_item(SENTINEL);
                }
            }

            #pragma omp critical
            printf("[Producer %d] Finished.\n", pid);

        } else {
            // Consumer
            int cid = tid - n_producers;
            while (1) {
                int item = get_item();
                if (item == SENTINEL) {
                    // Put the sentinel back for other consumers
                    put_item(SENTINEL);
                    break; // Exit loop
                }
                #pragma omp critical
                printf("    [Consumer %d] Consumed %d\n", cid, item);
                Sleep(2); // Simulate consumption time
            }
            #pragma omp critical
            printf("    [Consumer %d] Finished.\n", cid);
        }
    }

    omp_destroy_lock(&buf_lock);
    printf("All threads finished. Final count_items = %d\n", count_items);
    return 0;
}
