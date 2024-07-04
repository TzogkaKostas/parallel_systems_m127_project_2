all: monte_carlo_pi_mpi


monte_carlo_pi_mpi: ../common/monte_carlo_pi.c
	mpicc -Wall ../common/monte_carlo_pi.c -o monte_carlo_pi_mpi

clean:
	rm -rf *.o monte_carlo_pi_mpi