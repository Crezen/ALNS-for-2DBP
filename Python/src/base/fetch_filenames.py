import os.path
from base import param
from collections import deque

def fetch_filenames(params: param.AlgoParam):
	path_names = [params.path_data + '\\data']
	file_paths = deque()
	while len(path_names) != 0:
		path_name = path_names.pop()
		if os.path.isdir(path_name):
			for i in os.listdir(path_name):
				path_names.append(os.path.join(path_name, i))

		elif os.path.isfile(path_name):
			print(path_name)
			file_paths.appendleft(path_name)

	return file_paths
