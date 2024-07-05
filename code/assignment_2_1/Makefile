all: monte_carlo_pi_mpi


monte_carlo_pi_mpi: monte_carlo_pi.o common_functions.o
	mpicc -Wall monte_carlo_pi.o common_functions.o -o monte_carlo_pi_mpi

monte_carlo_pi.o: ../common/monte_carlo_pi.c ../common/common_functions.h
	mpicc -Wall -c ../common/monte_carlo_pi.c -o monte_carlo_pi.o

common_functions.o: ../common/common_functions.c ../common/common_functions.h
	mpicc -c ../common/common_functions.c

clean:
	rm -rf *.o monte_carlo_pi_mpi