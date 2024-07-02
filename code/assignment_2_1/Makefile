all: monte_carlo_pi

monte_carlo_pi: monte_carlo_pi.c ../common/timer.h
	mpicc -Wall monte_carlo_pi.c -o monte_carlo_pi

clean:
	rm -rf *.o monte_carlo_pi