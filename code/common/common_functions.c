#include <mpi.h>

double start_time() {
	double start;
	MPI_Barrier(MPI_COMM_WORLD);
	start = MPI_Wtime();

	return start;
}

double get_elapsed_time(double start) {
	double finish, elapsed, max_elapsed_time;

	MPI_Barrier(MPI_COMM_WORLD);
	finish = MPI_Wtime();
	elapsed = finish - start;

	MPI_Reduce(&elapsed, &max_elapsed_time, 1, MPI_DOUBLE, MPI_MAX, 0, 
				MPI_COMM_WORLD);

	return max_elapsed_time;
}