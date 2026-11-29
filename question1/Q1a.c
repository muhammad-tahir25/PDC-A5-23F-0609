#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]){
    int rank, p, x, result;

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    //getting process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    //total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    //exactly 4 processes required else error
    if (p != 4)
    {
        if (rank == 0)
            printf("Error: Exactly 4 processes required.\n");

        MPI_Finalize();
        return 1;
    }

    if (rank == 0)
    {
        x = 42;

        //blocking send to P1 with tag 1
        MPI_Send(&x, 1, MPI_INT, 1, 1, MPI_COMM_WORLD);

        printf("P0: Initialized %d, sent %d to P1\n", x, x);
    }
    else if (rank == 1)
    {
        //blocking receive from P0 with tag 1
        MPI_Recv(&x, 1, MPI_INT, 0, 1, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

        result = x * 2;

        //blocking send to P2 with tag 2
        MPI_Send(&result, 1, MPI_INT, 2, 2, MPI_COMM_WORLD);

        printf("P1: Received %d, sent %d to P2\n", x, result);
    }
    else if (rank == 2)
    {
        //blocking receive from P1 with tag 2
        MPI_Recv(&x, 1, MPI_INT, 1, 2, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

        result = x + 10;

        //blocking send to P3 with tag 3
        MPI_Send(&result, 1, MPI_INT, 3, 3, MPI_COMM_WORLD);

        printf("P2: Received %d, sent %d to P3\n", x, result);
    }
    else
    {
        //blocking receive from P2 with tag 3
        MPI_Recv(&x, 1, MPI_INT, 2, 3, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

        printf("P3: Received %d, final value = %d\n", x, x);
    }

    //no deadlock: each send has a matching receive
    return MPI_Finalize() != MPI_SUCCESS;
}