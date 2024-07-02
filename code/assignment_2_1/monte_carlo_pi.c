#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "../common/timer.h"
#include <mpi.h>

#define HELP_MESSAGE "Usage: %s -p <number of points>\n"

long long int 	g_circle_points = 0;


int parse_arguments(int argc, char* argv[], long long int *num_of_points) {
   for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			printf(HELP_MESSAGE, argv[0]);
			return 1;
		} 
		else if (strcmp(argv[i], "-p") == 0) {
			*num_of_points = strtoll(argv[i+1], NULL, 10);
		}
	}

	if (*num_of_points <= 0) {
		printf(HELP_MESSAGE, argv[0]);
		return 2;
	}
	printf("Number of Points: %lld\n", *num_of_points);

	return 0;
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

#ifdef MONTE_CARLO_PI_PTHREADS
void* _monte_carlo_circle_points_pthreads(void *data) {
	long long int my_circle_points;
	int my_rank = (long)data;

	my_circle_points = monte_carlo_circle_points(g_points_per_thread, my_rank);

	pthread_mutex_lock(&g_counter_mutex);
	g_circle_points += my_circle_points;
	pthread_mutex_unlock(&g_counter_mutex);
	return NULL;
}

long long int monte_carlo_circle_points_pthreads () {
	pthread_t *thread_handles;

	g_points_per_thread = g_num_of_points/(double)g_num_of_threads;
	thread_handles = malloc(g_num_of_threads*sizeof(pthread_t));
	pthread_mutex_init(&g_counter_mutex, NULL);

	for (long thread = 0; thread < g_num_of_threads; thread++) {
		pthread_create(&thread_handles[thread], NULL, 
				_monte_carlo_circle_points_pthreads, (void*) thread);
	}

	for (long thread = 0; thread < g_num_of_threads; thread++) {
		pthread_join(thread_handles[thread], NULL);
	}

	pthread_mutex_destroy(&g_counter_mutex);

	return g_circle_points;
}
#endif


int main(int argc, char* argv[]) {
	double estimated_pi;
	long long int circle_points = 0, total_circle_points = 0;
	double start, finish, elapsed, max_elapsed_time;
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

		for (int process=1; process < comm_sz; process++) {
        	MPI_Send(&points_per_process, 1, MPI_LONG_LONG, process, 0, 
						MPI_COMM_WORLD);
		}
	}
	else {
        MPI_Recv(&points_per_process, 1, MPI_LONG_LONG, 0, 0, MPI_COMM_WORLD, 
					MPI_STATUS_IGNORE);
	}

    MPI_Barrier(MPI_COMM_WORLD);
    start = MPI_Wtime();

	circle_points = monte_carlo_circle_points(points_per_process, my_rank);
	MPI_Reduce(&circle_points, &total_circle_points, 1, MPI_LONG_LONG, MPI_SUM, 0,
           MPI_COMM_WORLD);


    MPI_Barrier(MPI_COMM_WORLD);
    finish = MPI_Wtime();
    elapsed = finish - start;

    MPI_Reduce(&elapsed, &max_elapsed_time, 1, MPI_DOUBLE, MPI_MAX, 0, 
				MPI_COMM_WORLD);

	if (my_rank == 0) {
		estimated_pi = 4*total_circle_points/((double) num_of_points);

		printf("Estimated PI: %f\n", estimated_pi);
    	printf("Execution time: %f seconds\n", max_elapsed_time);
	}

    MPI_Finalize();

	return 0;
}