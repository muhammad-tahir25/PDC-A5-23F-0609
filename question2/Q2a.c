#include <stdio.h>
#include <mpi.h>

#define N 1000000

int arr[N], local[N];

int main(int argc, char *argv[]){
    int rank, p, i, chunk;
    long long local_sum = 0, total, expected;
    double start, end;

    //initialize MPI
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    //get process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    //total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    //ensure equal distribution
    if (N % p != 0)
    {
        if (rank == 0)
            printf("Error: Array cannot be divided equally.\n");

        MPI_Finalize(); //terminate MPI
        return 1;
    }

    chunk = N / p;

    //only root initializes the original array
    if (rank == 0)
    {
        for (i = 0; i < N; i++)
            arr[i] = i + 1;
    }

    //synchronize processes before timing
    MPI_Barrier(MPI_COMM_WORLD);

    //Start measuring parallel execution time
    start = MPI_Wtime();

    //blocking collective: distribute equal chunks
    MPI_Scatter(arr, chunk, MPI_INT, local, chunk,
                MPI_INT, 0, MPI_COMM_WORLD);

    //each process calculates its local sum
    for (i = 0; i < chunk; i++)
        local_sum += local[i];

    //blocking collective: combine sums at root
    MPI_Reduce(&local_sum, &total, 1, MPI_LONG_LONG_INT,
               MPI_SUM, 0, MPI_COMM_WORLD);

    //end timing
    end = MPI_Wtime();

    if (rank == 0)
    {
        expected = (long long)N * (N + 1) / 2;

        printf("Processes: %d\n", p);
        printf("Global sum: %lld\n", total);
        printf("Expected sum: %lld\n", expected);

        if (total == expected)
            printf("Verification: PASS\n");
        else
            printf("Verification: FAIL\n");

        printf("Execution time: %f seconds\n", end - start);
    }

    return MPI_Finalize() != MPI_SUCCESS;
}