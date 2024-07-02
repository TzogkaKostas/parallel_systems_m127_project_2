#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../common/matrix_functions.h"

void initialize_matrix(double *matrix[], int m, int n) {
	if (m <= 0 || n <= 0) {
		printf("%s: m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	*matrix = malloc(m*n*sizeof(double));
}

void initialize_vector(double *vector[], int m) {
	if (m <= 0) {
		printf("%s: m <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	*vector = malloc(m*sizeof(double));
}

void generate_matrix(double matrix[], int m, int n) {
	int i, j;

	if (!matrix || m <= 0 || n <= 0) {
		printf("%s: !matrix || m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++)
		for (j = 0; j < n; j++)
			matrix[i*n+j] = random()/((double) RAND_MAX);
}

void generate_matrix_rounded_non_zero(double matrix[], int m, int n, int max) {
	generate_matrix_rounded(matrix, m, n, max, 0);
}

void generate_matrix_rounded(double matrix[], int m, int n, int max, int allowZero) {
	int i, j;

	if (!matrix || m <= 0 || n <= 0) {
		printf("%s: !matrix || m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++)
		for (j = 0; j < n; j++)
			matrix[i*n+j] = random()%max + (allowZero ? 0 : 1);
}

void generate_upper_triangular_matrix(double matrix[], int m, int n) {
	int i, j;

	if (!matrix || m <= 0 || n <= 0) {
		printf("%s: !matrix || m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++)
		for (j = 0; j < n; j++)
			if (i <= j)
				matrix[i*n+j] = random()/((double) RAND_MAX);
			else
				matrix[i*n+j] = 0;
}

void generate_vector(double vector[], int m) {
	int i;

	if (!vector || m <= 0) {
		printf("%s: !vector || m <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++)
		vector[i] = random()/((double) RAND_MAX);
}

void generate_vector_rounded(double vector[], int m, int max) {
	int i;

	if (!vector || m <= 0) {
		printf("%s: !vector || m <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++)
		vector[i] = random()%max;
}

void print_matrix(double matrix[], int m, int n) {
	int i, j;

	if (!matrix || m <= 0 || n <= 0) {
		printf("%s: !matrix || m <= 0 || n <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++) {
		for (j = 0; j < n; j++)
			printf("%6.3f ", matrix[i*n + j]);
		printf("\n");
	}
	printf("\n");
}

static void print_vector(double matrix[], int m, int as_columns) {
	int i;

	if (!matrix || m <= 0) {
		printf("%s: !matrix || m <= 0\n", __PRETTY_FUNCTION__);
		return;
	}

	for (i = 0; i < m; i++) {
		printf("%6.3f %s", matrix[i], as_columns ? "\n" : "");
	}
	printf("\n\n");
}

void print_column_vector(double matrix[], int m) {
	print_vector(matrix, m, 1);
}

void print_row_vector(double matrix[], int m) {
	print_vector(matrix, m, 0);
}

void free_matrix(double matrix[]) {
	free(matrix);
}

void free_vector(double vector[]) {
	free(vector);
}