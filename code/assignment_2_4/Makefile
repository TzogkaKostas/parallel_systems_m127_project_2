all: monte_carlo_pi_hybrid monte_carlo_pi_mpi


monte_carlo_pi_mpi: monte_carlo_pi_hybrid.c
	mpicc -Wall monte_carlo_pi_hybrid.c -o monte_carlo_pi_mpi

# hybrid
monte_carlo_pi_hybrid: monte_carlo_pi_hybrid.c
	mpicc -Wall -fopenmp monte_carlo_pi_hybrid.c -o monte_carlo_pi_hybrid -DMONTE_CARLO_PI_OMP

clean:
	rm -rf *.o monte_carlo_pi_hybrid monte_carlo_pi_mpi