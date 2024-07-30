import matplotlib.pyplot as plt
from pathlib import Path
from os.path import abspath
import socket

g_REPEATS = 3

def print_execution_time(execution_time):
	print("Avg time of %d executions: %f secs" % (g_REPEATS, round(execution_time, 6)))


def plot_table(data, filename, figsize, display_on_screen=False):
	rounded_data = [[round(value, 6) if isinstance(value, float) else value for value in experiment] for experiment in data]

	plt.figure(figsize=figsize)
	plt.axis('off')
	plt.table(cellText=rounded_data, loc='center', cellLoc='center')
	fig = plt.figure(1)
	Path("./output").mkdir(parents=True, exist_ok=True)
	fig.savefig(filename, dpi=300)
	if display_on_screen:
		plt.show()
	print("Results have been saved to " + abspath(filename))

def safe_division(x, y):
	return x/y if y else 0

def get_machines_flag():
	hostname = socket.gethostname()

	machine_flag = " "
	if 'linux' in hostname:
		machine_flag = " -f ~/machines "

	return machine_flag