all: monte_carlo_pi_hybrid

monte_carlo_pi_hybrid: ../common/monte_carlo_pi.c
	mpicc -Wall -fopenmp ../common/monte_carlo_pi.c -o monte_carlo_pi_hybrid -DMONTE_CARLO_PI_OMP

clean:
	rm -rf *.o monte_carlo_pi_hybrid