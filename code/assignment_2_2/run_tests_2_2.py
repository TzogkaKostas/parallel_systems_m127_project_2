import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *

def run_executable(executable, size, num_of_processes, attempt):
	command = "mpiexec -n " + str(num_of_processes) + get_machines_flag() + executable + ' -s ' + str(size)

	if attempt == 0:
		print(command)

	result = subprocess.run([command], capture_output=True, text=True, shell=True)

	if result.returncode != 0:
		print("Error: ", command)
		print(result.stdout)

	return result.stdout


def parse_output(splitlines):
	size = 0
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "size":
			size = int(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return size, execution_time

def run_experiments(executable, size, num_of_processes):
	exec_times = []
	for i in range(g_REPEATS):
		output_pthreads = run_executable(executable, size, num_of_processes, i)
		size, exec_time_i, = parse_output(output_pthreads.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, matrix_sizes, num_of_processes_list):
	results = [['size', 'Processes', 
				'Execution Time - MPI', 'Speedup - MPI', 'Efficiency - MPI']]
	for size in matrix_sizes:
		for num_of_processes in num_of_processes_list:
			exec_time = run_experiments(executables[0], size, num_of_processes)
			print_execution_time(exec_time)

			if num_of_processes == 1:
				serial_exec_time = exec_time

			speedup = safe_division(serial_exec_time, exec_time)
			efficiency = speedup/num_of_processes

			results.append([size, num_of_processes, exec_time, speedup, efficiency])
	
	return results



g_executables = ['./matrix_vec_mult_mpi']
g_matrix_sizes = [10000, 20000]
g_num_of_processes_list = [1, 2, 4, 8, 16]

results = run_tests(g_executables, g_matrix_sizes, g_num_of_processes_list)
plot_table(results, "./output/assignment_2_2.png", (10, 12))
