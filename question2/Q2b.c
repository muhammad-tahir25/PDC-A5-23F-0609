#include <stdio.h>
#include <mpi.h>

int isPrime(int n){
    int i;

    if (n < 2)
        return 0;

    for (i = 2; i <= n / i; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int main(int argc, char *argv[]){
    int rank, p, range[2], chunk;
    int start, end, i, count = 0, total = 0;

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    //process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    //get total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int counts[p];

    //root reads command-line arguments
    if (rank == 0)
    {
        if (argc != 3 ||
            sscanf(argv[1], "%d", &range[0]) != 1 ||
            sscanf(argv[2], "%d", &range[1]) != 1 ||
            range[0] > range[1])
        {
            printf("Error: Enter a valid range.\n");

            // Abort all processes on invalid input
            MPI_Abort(MPI_COMM_WORLD, 1);
            return 1;
        }
    }

    // Blocking collective: broadcast both integers
    MPI_Bcast(range, 2, MPI_INT, 0, MPI_COMM_WORLD);

    // Divide range among processes
    chunk = (range[1] - range[0] + 1) / p;

    start = range[0] + rank * chunk;
    end = start + chunk - 1;

    // Last process handles remaining numbers
    if (rank == p - 1)
        end = range[1];

    // Count primes manually in assigned range
    for (i = start; i <= end; i++)
    {
        if (isPrime(i))
            count++;
    }

    // Blocking collective: collect local counts at root
    MPI_Gather(&count, 1, MPI_INT, counts, 1,
               MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        for (i = 0; i < p; i++)
        {
            printf("Process %d: %d primes\n", i, counts[i]);
            total += counts[i];
        }

        printf("Total primes between %d and %d: %d\n",
               range[0], range[1], total);
    }

    return MPI_Finalize() != MPI_SUCCESS;
}