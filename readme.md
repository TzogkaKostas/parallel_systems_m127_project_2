
# How to run the code
1. Enter the code directory: $ cd code
2. Run the automated bash script: $ ./run_all.sh

This script enters the directory of each 'assignment' directory, builds the executable(s) and runs the experiments. The results of the experiments are plotted in a table and saved as a .png file in a directory called 'output' inside each 'assignment' directory.

# Directory structure

The 'code' directory contains all the code of the repository. There is a directory for each assignment of Project 2 (assignment_2_1, assignment_2_2 etc).

Each 'assignment' directory, contains the code for the corresponding assignment, a makefile to build the executable(s) and a python script that can be used to run various experiments.
The results of the python script are plotted in a table and saved as a .png file in a directory called 'output' inside each 'assignment' directory.

- Assignment 2.1
  - monte_carlo_pi_mpi: Parallelization using MPI.
- Assignment 2.2
  - matrix_vec_mult_mpi: Matrix-vector multiplication using MPI.
- Assignment 2.4
  - monte_carlo_pi_hybrid: Hybrid parallelization using MPI and OpenMP.
- Assignment 2.5
  - cuda course: course completion screenshots and nbody source code



The 'report' directory contains the results from the experiments and a markdown report file.