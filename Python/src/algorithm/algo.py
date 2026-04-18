from algorithm.heuristic import *
from base import *


def run(algo_param: AlgoParam):
	paths = fetch_filenames(algo_param)
	[lower_bound, instances] = read_dataset(paths)

	# only run test instances
	# test_instances = read_testset(algo_param.path_data)

	total_ub = 0

	impr_FA = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
	impr_RD = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
	impr_RC = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
	impr_FB = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]

	with open(algo_param.path_result + '/' + algo_param.algorithm_id + '.csv', 'w+') as file:
		file.write('instance,W,H,#item,algo,time_limit,ub,time')

	for k, inst in enumerate(instances):
		# if inst.instance_id in test_instances:
		if inst.instance_id.find(algo_param.instance_id_prefix) != -1:
			heu = Heuristic(inst, algo_param.path_result + '\\',
		   						algo_param.time_limit,
								algo_param.random_seed,
								algo_param.iter_limit_localsearch,
								algo_param.iter_limit_UCT)
			sol, t1, t2, t3, t4 = heu.run()
			n = int(k/50)
			impr_FA[n] += t1
			impr_RD[n] += t2
			impr_RC[n] += t3
			impr_FB[n] += t4
			total_ub += sol.obj()

			with open(algo_param.path_result + '/' + algo_param.algorithm_id + '.csv', 'a+') as file:
				file.write('\n' + inst.instance_id + ',' +
				           str(inst.bin_.width) + ',' +
				           str(inst.bin_.height) + ',' +
				           str(inst.item_count) + ',' +
				           algo_param.algorithm_id + ',' +
				           str(algo_param.time_limit) + ',' +
				           str(sol.obj()) + ',' +
				           str(time.time() - heu.time_start))

	print('impr_FA= ' + str(impr_FA))
	print('impr_RD= ' + str(impr_RD))
	print('impr_RC= ' + str(impr_RC))
	print('impr_FB= ' + str(impr_FB))
	print(algo_param.instance_id_prefix + "  total_ub = " + str(total_ub))
	print('lower_bound: ' + str(lower_bound))

def read_testset(path: str) -> set[str]:
	test_instances = set()
	with open(path + '\\test.txt', 'r') as file:
		for line in file.readlines():
			test_instances.add(line[:-1])
	return test_instances

def read_dataset(paths: list[str]) -> list[int, list[Bpp2d]]:
	instances = []
	lowerbound = 0
	for path in paths:
		with open(path, 'r') as file:
			content = file.read()
		contents = []
		for s in content.splitlines():
			if len(s) == 0:
				continue
			if len(contents) != 0 and s.find("PROBLEM CLASS") != -1:
				inst = parse_bpp(contents)
				instances.append(inst)
				lowerbound += inst.lower_bound
				contents = []
			contents.append(s)

		inst = parse_bpp(contents)
		lowerbound += inst.lower_bound
		instances.append(inst)

	with open('D://Work//2DPacking//2D_Packing//problem//2dbpp//lowerbound.txt') as file:
		for i, line in enumerate(file.readlines()):
			instances[i] = instances[i]._replace(lower_bound = int(line[:-1]))

	return [lowerbound, instances]


def parse_bpp(contents: list[str]) -> Bpp2d:
	bpp_data = []
	for line in contents:
		bpp_data.append(line.replace("PROBLEM CLASS", "")
		                .replace("N. OF ITEMS", "")
		                .replace("RELATIVE AND ABSOLUTE N. OF INSTANCE", "")
		                .replace("HBIN,WBIN", "")
		                .replace("H(I),W(I),I=1,...,N", "")
		                .strip())
	class_num = bpp_data[0]
	item_count = bpp_data[1]
	inst_related_num = bpp_data[2].split()[0]
	instance_id = "class" + class_num + '_' + item_count + '_' + inst_related_num

	bin_data = bpp_data[3].split()
	[bin_width, bin_height] = [int(bin_data[1]), int(bin_data[0])]
	bin_area = bin_width * bin_height
	bin_ = Bin2d(
		width=bin_width,
		height=bin_height,
		area=bin_area
	)

	items = []
	items_area = 0
	lower_bound = 0
	sum_by_same_width = 0
	sum_by_same_height = 0
	for line in bpp_data[4:]:
		item_data = line.split()
		[width, height] = [int(item_data[1]), int(item_data[0])]
		item_area = width*height
		item = Item2d(
			width=width,
			height=height,
			area=item_area
		)
		items_area += item_area
		items.append(item)

		if width > 0.5 * bin_width and height > 0.5 * bin_height:
			lower_bound += 1
		elif width == 0.5 * bin_width and height > 0.5 * bin_height:
			sum_by_same_width += 0.5
		elif width > 0.5 * bin_width and height == 0.5 * bin_height: 
			sum_by_same_height += 0.5

	lower_bound += math.ceil(sum_by_same_height) + math.ceil(sum_by_same_width)
	lower_bound = max(int(items_area/bin_area) + 1, lower_bound)

	bpp2d = Bpp2d(instance_id=instance_id,
	              item_count=int(item_count),
	              bin_=bin_,
	              items=sorted(items, key=lambda this: - this.area),
				  lower_bound=lower_bound)

	return bpp2d
