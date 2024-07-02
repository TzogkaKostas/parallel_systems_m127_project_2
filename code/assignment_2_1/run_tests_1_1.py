import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *



def run_executable(executable, iterations, num_of_threads, attempt):
	if num_of_threads == -1:
		arguments = ['-n', str(iterations)]
	else:
		arguments = ['-n', str(iterations), '-p', str(num_of_threads)]

	if attempt == 0:
		print(executable, ' '.join(arguments))

	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	num_of_threads = 1
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Number of Points":
			num_of_points = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Estimated PI":
			estimated_PI = float(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_threads, num_of_points, estimated_PI, execution_time

def run_experiments(executable, num_of_points, num_of_threads):
	exec_times = []
	for i in range(g_REPEATS):
		output_serial = run_executable(executable, num_of_points, num_of_threads, i)
		threads, points, estimated_PI, exec_time_i = parse_output(output_serial.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time



def run_tests(executables, num_of_points_list, num_of_threads_list):
	results = [['Number of Points', 'Threads',
				'Execution Time - Serial', 
				'Execution Time - Pthreads', 'Speedup - Pthreads', 'Efficiency - Pthreads',
				'Execution Time - OpenMP', 'Speedup - OpenMP', 'Efficiency - OpenMP']]
	
	serial_exec_time = 0
	for num_of_points in num_of_points_list:
		for num_of_threads in num_of_threads_list:
			if num_of_threads == 1:
				exec_time = run_experiments(executables[0], num_of_points, -1)
				print_execution_time(exec_time)
				serial_exec_time = exec_time
			else:
				exec_time = 0

			exec_time2 = run_experiments(executables[1], num_of_points, num_of_threads)
			print_execution_time(exec_time2)
			speedup2 = safe_division(serial_exec_time, exec_time2)
			efficiency2 = speedup2/num_of_threads

			exec_time3 = run_experiments(executables[2], num_of_points, num_of_threads)
			print_execution_time(exec_time3)
			speedup3 = safe_division(serial_exec_time, exec_time3)
			efficiency3 = speedup3/num_of_threads

			results.append(['{:.2e}'.format(num_of_points), num_of_threads,
				   			str(exec_time),
				   			str(exec_time2), str(speedup2), str(efficiency2),
				   			str(exec_time3), str(speedup3), str(efficiency3)])
	
	return results



g_executables = ['./monte_carlo_pi', './monte_carlo_pi_pthreads', './monte_carlo_pi_omp']
g_num_of_points_list = [1000000000*(10**i) for i in range(2)]
g_num_of_threads_list = [1, 2, 4, 8, 16, 32]

# g_num_of_points_list = [10000*(10**i) for i in range(2)]
# g_num_of_threads_list = [1, 2, 4, 8]

results = run_tests(g_executables, g_num_of_points_list, g_num_of_threads_list)
plot_table(results, "./output/assignment_1_1.png", (8, 6))
