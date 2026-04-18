class AlgoParam:
	def __init__(self,
	             problem_id: str,
	             path_data: str,
	             path_result: str,
	             instance_id_prefix: str,
	             instance_id_ext: str,
	             server: str,
	             algorithm_id: str,
	             time_limit: int,
	             iter_limit_localsearch: int,
	             iter_limit_UCT: int,
	             random_seed: int,
	             threads: int
	             ):
		self.problem_id = problem_id
		self.path_data = path_data
		self.path_result = path_result
		self.instance_id_prefix = instance_id_prefix
		self.instance_id_ext = instance_id_ext
		self.server = server
		self.algorithm_id = algorithm_id
		self.time_limit = time_limit
		self.iter_limit_localsearch = iter_limit_localsearch
		self.iter_limit_UCT = iter_limit_UCT
		self.random_seed = random_seed
		self.threads = threads
