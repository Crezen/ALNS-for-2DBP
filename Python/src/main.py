from algorithm import *

if __name__ == '__main__':
	time_start = time.time()
	print('Algorithm Run')
	algo = AlgoParam(
		problem_id="2dbpp",
		path_data="D:\\Work\\2DPacking\\2D_Packing\\problem\\2dbpp",
		path_result="D:\\Work\\2DPacking\\2D_Packing\\result\\2dbpp",
		instance_id_prefix="class",
		instance_id_ext=".2bp",
		server="localhost",
		algorithm_id="alns",
		time_limit=60,
		iter_limit_localsearch=500,
		iter_limit_UCT=3000,
		random_seed=15,
		threads=1,
	)
	run(algo)
	time_end = time.time()
	print(str(time_end - time_start) + 's')