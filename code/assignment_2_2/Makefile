all: matrix_vec_mult_mpi

matrix_vec_mult_mpi: matrix_vec_mult_mpi.o matrix_functions.o common_functions.o
	mpicc -Wall matrix_vec_mult_mpi.o matrix_functions.o common_functions.o -o matrix_vec_mult_mpi

matrix_vec_mult_mpi.o: matrix_vec_mult_mpi.c ../common/matrix_functions.h ../common/common_functions.h
	mpicc -Wall -c matrix_vec_mult_mpi.c -o matrix_vec_mult_mpi.o

matrix_functions.o: ../common/matrix_functions.c ../common/matrix_functions.h
	mpicc -c ../common/matrix_functions.c

common_functions.o: ../common/common_functions.c ../common/common_functions.h
	mpicc -c ../common/common_functions.c

clean:
	rm -rf *.o matrix_vec_mult_mpi