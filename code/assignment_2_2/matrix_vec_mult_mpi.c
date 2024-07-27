
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../common/matrix_functions.h"
#include "../common/common_functions.h"
#include <mpi.h>

#define HELP_MESSAGE "Usage: %s -s <size> \n"


int parse_arguments(int argc, char* argv[], int *size) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-s") == 0) {
			*size = atoi(argv[i+1]);
		}
	}

	if (*size <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}

	printf("size: %d\n", *size);

	return 0;
}

void matrix_multiplication(double matrix_A[], double vector_x[], double vector_y[], int size, int size_per_process) {
	int i, j;
	double sum;

	for (i = 0; i < size; i++) {
		sum = 0.0;
		for (j = 0; j < size_per_process; j++) {
			sum += matrix_A[i*size_per_process+j]*vector_x[j];
		}
		vector_y[i] = sum;
	}

	return;
}

void matrix_multiplication_mpi(double matrix_A[], double vector_x[], double vector_y[], int size, int size_per_process) {
	double *local_matrix_A = NULL;
	double *local_vector_x = NULL;
	double *local_vector_y = NULL;

	MPI_Bcast(&size_per_process, 1, MPI_INT, 0, MPI_COMM_WORLD);
	MPI_Bcast(&size, 1, MPI_INT, 0, MPI_COMM_WORLD);

	initialize_matrix(&local_matrix_A, size, size_per_process);
	initialize_vector(&local_vector_x, size_per_process);
	initialize_vector(&local_vector_y, size);

	MPI_Scatter(vector_x, size_per_process, MPI_DOUBLE, local_vector_x, size_per_process, MPI_DOUBLE, 0, MPI_COMM_WORLD);

	MPI_Datatype col_type, col_type_resized;
	MPI_Type_vector(size, size_per_process, size, MPI_DOUBLE, &col_type);
	MPI_Type_create_resized(col_type, 0, size_per_process*sizeof(double), &col_type_resized);
	MPI_Type_commit(&col_type_resized);

	MPI_Scatter(matrix_A, 1, col_type_resized, local_matrix_A, size*size_per_process, MPI_DOUBLE, 0, MPI_COMM_WORLD);

	matrix_multiplication(local_matrix_A, local_vector_x, local_vector_y, size, size_per_process);

	MPI_Reduce(local_vector_y, vector_y, size, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

	free_matrix(local_matrix_A);
	free_vector(local_vector_x);
	free_vector(local_vector_y);
}


int main(int argc, char* argv[]) {
	double start, max_elapsed_time;
	int size;
	double *matrix_A = NULL;
	double *vector_x = NULL;
	double *vector_y = NULL;
	int comm_sz, my_rank, size_per_process;

	MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
	MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

	if (my_rank == 0) {
		if (parse_arguments(argc, argv, &size) != 0)
			return 1;

		initialize_matrix(&matrix_A, size, size);
		initialize_vector(&vector_x, size);
		initialize_vector(&vector_y, size);

		generate_matrix_rounded_non_zero(matrix_A, size, size, 100);
		generate_vector_rounded(vector_x, size, 100);

		size_per_process = size/comm_sz;
	}

	start = start_time();

	matrix_multiplication_mpi(matrix_A, vector_x, vector_y, size, size_per_process);

	max_elapsed_time = get_elapsed_time(start);

	if (my_rank == 0) {

		// #ifdef DEBUG
		print_matrix(matrix_A, size, size);
		print_column_vector(vector_x, size);
		print_column_vector(vector_y, size);
		// #endif
		printf("Execution time: %f seconds\n", max_elapsed_time);
		
		free_matrix(matrix_A);
		free_vector(vector_x);
		free_vector(vector_y);
	}

	MPI_Finalize();

	return 0;
}
