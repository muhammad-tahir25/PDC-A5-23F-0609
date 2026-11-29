#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]){
    int rank, p, i, j, correct = 1;

    if (MPI_Init(&argc, &argv) != MPI_SUCCESS)
        return 1;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int local_data[p], recv_buf[p];

    //initialize local array
    for (i = 0; i < p; i++)
        local_data[i] = rank * 10 + i;

    //keep own value without sending a message to itself
    recv_buf[rank] = local_data[rank];

    for (j = 0; j < p; j++)
    {
        //skip communication with itself
        if (j == rank)
            continue;

        //deadlock prevention: lower rank sends first
        if (rank < j)
        {
            //blocking send to process j
            MPI_Send(&local_data[j], 1, MPI_INT, j, 0,
                     MPI_COMM_WORLD);

            //blocking receive from process j
            MPI_Recv(&recv_buf[j], 1, MPI_INT, j, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        else
        {
            //higher rank receives first to avoid deadlock
            MPI_Recv(&recv_buf[j], 1, MPI_INT, j, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            //blocking send to process j
            MPI_Send(&local_data[j], 1, MPI_INT, j, 0,
                     MPI_COMM_WORLD);
        }
    }

    printf("Process %d: recv_buf = [", rank);

    for (i = 0; i < p; i++)
    {
        printf("%d", recv_buf[i]);

        if (i != p - 1)
            printf(", ");

        //verify received value
        if (recv_buf[i] != i * 10 + rank)
            correct = 0;
    }

    if (correct)
        printf("] - PASS\n");
    else
        printf("] - FAIL\n");

    return MPI_Finalize() != MPI_SUCCESS || !correct;
}