import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *

def run_executable(executable, m, n, num_of_threads, schedule, attempt):
	arguments = ['-m', str(m), '-n', str(n), '-t', str(num_of_threads)]

	if attempt == 0:
		if schedule:
			print('export OMP_SCHEDULE="' + schedule + '"; ', end="")
		print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	num_of_threads = 1
	scheduling_type = ""
	rows_M = rows_N = 0
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "size_M":
			rows_M = int(splits[1])
		if splits[0] == "size_N":
			rows_N = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])
		elif splits[0] == "Scheduling type":
			scheduling_type = splits[1]


	return num_of_threads, rows_M, rows_N, execution_time, scheduling_type

def run_experiments(executable, m, n, num_of_threads, schedule):
	exec_times = []
	for i in range(g_REPEATS):
		output_pthreads = run_executable(executable, m, n, num_of_threads, schedule, i)
		threads, rows_M, rows_N, exec_time_i, scheduling_type = parse_output(output_pthreads.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, matrix_sizes, num_of_threads_list, schedules):
	results = [['m', 'n', 'Threads', 'Schedule Type', 'Execution Time', 'Speedup', 'Efficiency']]
	for (m, n) in matrix_sizes:
		for num_of_threads in num_of_threads_list:
			for schedule in schedules:
				os.environ["OMP_SCHEDULE"] = schedule
				exec_time = run_experiments(executables[0], m, n, num_of_threads, schedule)
				print_execution_time(exec_time)

				if num_of_threads == 1:
					serial_exec_time = exec_time

				speedup = safe_division(serial_exec_time, exec_time)
				efficiency = speedup/num_of_threads

				results.append([m, n, num_of_threads, schedule, exec_time, speedup, efficiency])
	
	return results



g_executables = ['./matrix_vec_mult_mpi']
g_matrix_sizes = [(10000, 10000)]
g_num_of_threads_list = [1, 2, 4, 8]
g_schedules = ['static', 'static,1', 'guided', 'dynamic,1']

# g_matrix_sizes = [(1000, 1000), (2000, 2000)]

results = run_tests(g_executables, g_matrix_sizes, g_num_of_threads_list, g_schedules)
plot_table(results, "./output/assignment_1_3.png", (10, 12))
