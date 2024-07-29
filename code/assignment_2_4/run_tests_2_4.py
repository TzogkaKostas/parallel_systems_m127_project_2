import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *



def run_executable(executable, iterations, num_of_processes, num_of_threads, attempt):
	command = "mpiexec -n " + str(num_of_processes) + get_machines_flag() + executable + ' -p ' + str(iterations) + ' -t ' + str(num_of_threads)

	if attempt == 0:
		print(command)

	result = subprocess.run([command], capture_output=True, text=True, shell=True)

	if result.returncode != 0:
		print("Error: ", command)
		print(result.stdout)

	return result.stdout
	

def parse_output(splitlines):
	num_of_processes = 1
	num_of_points = estimated_PI = execution_time = 0
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Number of Points":
			num_of_points = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_processes = int(splits[1])
		elif splits[0] == "Estimated PI":
			estimated_PI = float(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_processes, num_of_points, estimated_PI, execution_time

def run_experiments(executable, num_of_points, num_of_processes, num_of_threads):
	exec_times = []
	for i in range(g_REPEATS):
		output = run_executable(executable, num_of_points, num_of_processes, num_of_threads, i)
		threads, points, estimated_PI, exec_time_i = parse_output(output.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time



def run_tests(executables, num_of_points_list, g_num_of_processes_list, g_num_of_threads_list):
	results = [['Number of Points', 'Processes', 'Threads',
				'Execution Time - MPI', 'Speedup - MPI', 'Efficiency - MPI']]
	
	serial_exec_time = 0
	for num_of_points in num_of_points_list:
		for num_of_processes in g_num_of_processes_list:
			for num_of_threads in g_num_of_threads_list:

				exec_time = run_experiments(executables[0], num_of_points, num_of_processes, num_of_threads)
				print_execution_time(exec_time)

				if num_of_processes == 1 and num_of_threads == 1:
					serial_exec_time = exec_time

				speedup = safe_division(serial_exec_time, exec_time)
				efficiency = speedup/num_of_processes

				results.append(['{:.2e}'.format(num_of_points), num_of_processes, num_of_threads,
								str(exec_time), str(speedup), str(efficiency)])
	
	return results


g_executables = ['./monte_carlo_pi_hybrid']
g_num_of_points_list = [1000000000*(10**i) for i in range(2)]
g_num_of_processes_list = [1, 2, 4, 8, 16]
g_num_of_threads_list = [1, 2, 4]

# g_num_of_points_list = [10000*(10**i) for i in range(1)]
# g_num_of_processes_list = [4]
# g_num_of_threads_list = [2]

results = run_tests(g_executables, g_num_of_points_list, g_num_of_processes_list, g_num_of_threads_list)
plot_table(results, "./output/assignment_2_4.png", (8, 6))
