#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]){
    int rank, p, next, prev, received;
    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    //getting urrent process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    //total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    //check process count and version
    if (p < 2 || argc != 2 ||
        (argv[1][0] != '1' && argv[1][0] != '2') ||
        argv[1][1] != '\0')
    {
        if (rank == 0)
            printf("Error: Use at least 2 processes and version 1 or 2.\n");

        MPI_Finalize();
        return 1;
    }

    next = (rank + 1) % p;
    prev = (rank - 1 + p) % p;

    if (argv[1][0] == '1')
    {
        //version 1-> Blocking communication

        //deadlock prevention: even processes send first
        if (rank % 2 == 0)
        {
            //blocking send to next process
            MPI_Send(&rank, 1, MPI_INT, next, 0, MPI_COMM_WORLD);

            //blocking receive from previous process
            MPI_Recv(&received, 1, MPI_INT, prev, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        else
        {
            //odd processes receive first to break circular wait
            MPI_Recv(&received, 1, MPI_INT, prev, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            //blocking send to next process
            MPI_Send(&rank, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
        }
    }
    else
    {
        //version2-> Non-blocking communication
        MPI_Request requests[2];

        //non blocking receive from previous process
        MPI_Irecv(&received, 1, MPI_INT, prev, 0,
                  MPI_COMM_WORLD, &requests[0]);

        //no blocking send to next process
        MPI_Isend(&rank, 1, MPI_INT, next, 0,
                  MPI_COMM_WORLD, &requests[1]);

        //wait for both operations to complete
        //do not access received or modify rank before completion
        MPI_Waitall(2, requests, MPI_STATUSES_IGNORE);
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, rank, next, received, prev);

    return MPI_Finalize() != MPI_SUCCESS;
}