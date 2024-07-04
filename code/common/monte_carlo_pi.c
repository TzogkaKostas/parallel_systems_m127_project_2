#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "../common/timer.h"
#include <mpi.h>
#ifdef MONTE_CARLO_PI_OMP
#include <omp.h>
#endif

#ifdef MONTE_CARLO_PI_OMP
#define HELP_MESSAGE "Usage: %s -p <number of points> -t <number of threads>\n"
#else
#define HELP_MESSAGE "Usage: %s -p <number of points>\n"
#endif


#ifdef MONTE_CARLO_PI_OMP
int 			g_num_of_threads = 0;
#endif


int parse_arguments(int argc, char* argv[], long long int *num_of_points) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-p") == 0) {
			*num_of_points = strtoll(argv[i+1], NULL, 10);
		}
		#ifdef MONTE_CARLO_PI_OMP
		else if (strcmp(argv[i], "-t") == 0) {
			g_num_of_threads = atoi(argv[i+1]);
		}
		#endif
	}

	if (*num_of_points <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}
	printf("Number of Points: %lld\n", *num_of_points);

	#ifdef MONTE_CARLO_PI_OMP
	if (g_num_of_threads <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 3;
	}
	printf("Number of Threads: %d\n", g_num_of_threads);
	#endif

	return 0;
}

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

/**
 * Get a random number between -1 and 1
 */
double get_random_number(unsigned *seed) {
	return (rand_r(seed)/(double)RAND_MAX)*2 - 1;
}

double get_square_distance(double point_x, double point_y) {
	return point_x*point_x + point_y*point_y;
}

long long int monte_carlo_circle_points(long long int num_of_points, int my_rank) {
	double x, y;
	long long int circle_points, point;
	unsigned seed = my_rank + 1;

	circle_points = 0;
	for (point = 0; point < num_of_points; point++) {
		x = get_random_number(&seed);
		y = get_random_number(&seed);
		if (get_square_distance(x, y) <= 1) 
			circle_points++;
	}

	return circle_points;
}

#ifdef MONTE_CARLO_PI_OMP
long long int monte_carlo_circle_points_omp(long long int num_of_points, int my_rank) {
	long long int total_circle_points = 0;
	long long int points_per_thread = 0;

	points_per_thread = num_of_points/(double)g_num_of_threads;

	#pragma omp parallel reduction (+: total_circle_points) num_threads(g_num_of_threads) 
	{
		// unique_id is used as a seed, so we need to use a different value for each thread
		long unique_id = my_rank*10 + omp_get_thread_num();

		total_circle_points += monte_carlo_circle_points(points_per_thread, unique_id);;
	}

	return total_circle_points;
}
#endif


int main(int argc, char* argv[]) {
	double estimated_pi;
	long long int circle_points = 0, total_circle_points = 0;
	double start, max_elapsed_time;
	int comm_sz, my_rank;
	long long int num_of_points = 0;
	long long int points_per_process = 0;


	MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
	MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

	if (my_rank == 0) {
		if (parse_arguments(argc, argv, &num_of_points) != 0)
			return 1;

		points_per_process = num_of_points/comm_sz;
	}

	MPI_Bcast(&points_per_process, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);
	#ifdef MONTE_CARLO_PI_OMP
	MPI_Bcast(&g_num_of_threads, 1, MPI_INT, 0, MPI_COMM_WORLD);
	#endif

	start = start_time();

	#ifdef MONTE_CARLO_PI_OMP
	circle_points = monte_carlo_circle_points_omp(points_per_process, my_rank);
	#else
	circle_points = monte_carlo_circle_points(points_per_process, my_rank);
	#endif

	MPI_Reduce(&circle_points, &total_circle_points, 1, MPI_LONG_LONG, MPI_SUM, 0,
		   MPI_COMM_WORLD);

	max_elapsed_time = get_elapsed_time(start);

	if (my_rank == 0) {
		printf("\n\n\n\ntotal: %lld\n", total_circle_points);
		estimated_pi = 4*total_circle_points/((double) num_of_points);

		printf("Estimated PI: %f\n", estimated_pi);
		printf("Execution time: %f seconds\n", max_elapsed_time);
	}

	MPI_Finalize();

	return 0;
}