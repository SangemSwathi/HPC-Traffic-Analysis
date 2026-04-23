#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20   // Total number of road segments

int main(int argc, char *argv[]) {
    int rank, size;
    int data[N];
    int local_n;
    int *local_data;
    int local_max, global_max;

    // Initialize MPI
    MPI_Init(&argc, &argv);

    // Get process rank and total processes
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Divide data among processes
    local_n = N / size;
    local_data = (int *)malloc(local_n * sizeof(int));

    // Master process generates traffic data
    if (rank == 0) {
        srand(time(NULL));
        printf("Traffic Data (vehicles per road):\n");
        for (int i = 0; i < N; i++) {
            data[i] = rand() % 100;  // random values (0–99)
            printf("%d ", data[i]);
        }
        printf("\n\n");
    }

    // Distribute data to all processes
    MPI_Scatter(data, local_n, MPI_INT, local_data, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process finds local maximum
    local_max = local_data[0];
    for (int i = 1; i < local_n; i++) {
        if (local_data[i] > local_max) {
            local_max = local_data[i];
        }
    }

    printf("Process %d → Local Max Traffic = %d\n", rank, local_max);

    // Combine results to find global maximum
    MPI_Reduce(&local_max, &global_max, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);

    // Master prints final result
    if (rank == 0) {
        printf("\n🚨 Most Congested Road Traffic = %d vehicles\n", global_max);
    }

    // Free memory and finalize MPI
    free(local_data);
    MPI_Finalize();

    return 0;
}