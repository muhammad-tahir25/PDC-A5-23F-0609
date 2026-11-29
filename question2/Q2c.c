#include <stdio.h>
#include <mpi.h>

#define M 8

int main(int argc, char *argv[]){
    int rank, p, rows, i, j;
    int A[M][M], x[M], y[M];
    int local_A[M][M], local_y[M];
    int serial, correct = 1;

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    //process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    //total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    //ensure equal distribution of matrix rows
    if (M % p != 0)
    {
        if (rank == 0)
            printf("Error: Rows cannot be divided equally.\n");

        MPI_Finalize();
        return 1;
    }

    rows = M / p;

    //root initializes matrix and vector
    if (rank == 0)
    {
        for (i = 0; i < M; i++)
        {
            x[i] = i + 1;

            for (j = 0; j < M; j++)
                A[i][j] = i + j;
        }
    }

    //blocking collective: send complete vector to all
    MPI_Bcast(x, M, MPI_INT, 0, MPI_COMM_WORLD);

    //blocking collective: distribute matrix rows
    MPI_Scatter(A, rows * M, MPI_INT, local_A,
                rows * M, MPI_INT, 0, MPI_COMM_WORLD);

    //each process multiplies its assigned rows
    for (i = 0; i < rows; i++)
    {
        local_y[i] = 0;

        for (j = 0; j < M; j++)
            local_y[i] += local_A[i][j] * x[j];
    }

    //blocking collective: collect results at root
    MPI_Gather(local_y, rows, MPI_INT, y, rows,
               MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("Processes: %d\n", p);

        printf("Parallel result: ");

        for (i = 0; i < M; i++)
            printf("%d ", y[i]);

        printf("\nSerial result:   ");

        // Compute serial result for verification
        for (i = 0; i < M; i++)
        {
            serial = 0;

            for (j = 0; j < M; j++)
                serial += A[i][j] * x[j];

            printf("%d ", serial);

            // Compare serial and parallel results
            if (serial != y[i])
                correct = 0;
        }

        if (correct)
            printf("\nVerification: PASS\n");
        else
            printf("\nVerification: FAIL\n");
    }

    return MPI_Finalize() != MPI_SUCCESS;
}