import time
import random
from algorithm.solution import *
import math


class Heuristic:
	def __init__(self, inst: Bpp2d,
	             result_path: str,
	             time_limit: int,
	             random_seed: int,
	             iter_limit_localsearch: int,
	             iter_limit_UCT: int):
		self.result_path = result_path
		self.random_seed = random_seed
		self.time_limit = time_limit
		self.iter_limit_localsearch = iter_limit_localsearch
		self.iter_limit_UCT = iter_limit_UCT

		self.time_start = 0.0
		self.inst = inst
		self.items = inst.items

		self.iter_FA = 0
		self.iter_RD = 0
		self.iter_RC = 0
		self.iter_FB = 0

		self.impr_FA = 0
		self.impr_RD = 0
		self.impr_RC = 0
		self.impr_FB = 0

		self.total_iter = 0

	def run(self) -> Bpp2dSol:
		self.time_start = time.time()
		random.seed(self.random_seed)

		print('\n' + self.inst.instance_id + '\tlower_bound->\t' + str(self.inst.lower_bound) + ' :')

		# run heuristic
		sol = Bpp2dSol(self.inst.instance_id)
		# self.pre_locate(sol)
		self.construct(sol)
		print('\tconstruct->\tobj->\t' + str(sol.obj()) + '\ttime->\t' + str(time.time() - self.time_start) + 's')
		sol = self.local_search(sol)
		sol = self.UCT(sol)

		# output
		print('\tfinal_obj->\t' + str(sol.obj()) + '\ttime->\t' + str(time.time() - self.time_start) + 's')
		sol.write_html(self.result_path)

		print('impr_FA->\t' + str(self.impr_FA) + '\timpr_RC->\t' + str(self.impr_RC) + '\timpr_FB->\t' + str(
			self.impr_FB) + '\timpr_RD->\t' + str(self.impr_RD))
		print('iter_FA->\t' + str(self.iter_FA) + '\titer_RC->\t' + str(self.iter_RC) + '\titer_FB->\t' + str(
			self.iter_FB) + '\titer_RD->\t' + str(self.iter_RD))

		return sol, self.impr_FA, self.impr_RD, self.impr_RC, self.impr_FB

	def pre_locate(self, sol: Bpp2dSol):
		width = self.inst.bin_.width
		height = self.inst.bin_.height
		for index, item in enumerate(self.items):
			if item.width > 0.5 * width and item.height > 0.5 * height:
				sol.open_new_bin(self.inst.bin_)
				sol.packs[-1].pre_locate = True
				sol.packs[-1].place_item(0, 0, item)
				sol.packs[-1].record_skylines.append((sol.packs[-1].skyline.clone(),
				                                      len(sol.packs[-1].placements) - 1,
				                                      sol.packs[-1].used,
				                                      sol.packs[-1].waste))
				self.items.pop(index)
		if len(sol.packs) != 0:
			sol.sort()

	def construct(self, sol: Bpp2dSol):
		while len(self.items) != 0:
			if len(sol.packs) == 0 or sol.packs[-1].used != 0:
				sol.open_new_bin(self.inst.bin_)

			best_fits = []
			available = 0
			for bin_id, pack in enumerate(sol.packs):
				available += pack.bin_.area - pack.used - pack.waste
				best_fit = None
				while best_fit is None and pack.skyline.is_empty() is False:
					i, x1, x2, depth = pack.skyline.lowest_segments()
					h1 = pack.skyline.h1(i)
					h2 = pack.skyline.h2(i)
					width = x2 - x1 + 1

					for index, item in enumerate(self.items):
						if item.width <= width and item.height <= depth:
							b1 = item.width == width
							b2 = item.height == h1
							b3 = item.height == h2
							fitness = b1 + (b2 or b3) + (b1 and b2 and b3) + item.area / available / (bin_id + 1)
							if best_fit is None or fitness >= best_fit[4]:
								y1 = pack.bin_.height - depth
								if b3 or (not b2 and h2 > h1):
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								else:
									best_fit = (bin_id, x1, y1, index, fitness)
					if best_fit is None:
						pack.record_skylines.append((pack.skyline.clone(),
						                             len(pack.placements) - 1,
						                             pack.used,
						                             pack.waste))
						pack.waste += min(h1, h2) * width
						pack.skyline.remove_wasted(i)
				if best_fit is not None:
					best_fits.append(best_fit)
			assert len(best_fits) != 0
			best_fit = max(best_fits, key=lambda this: this[4])
			sol.packs[best_fit[0]].place_item(
				best_fit[1],
				best_fit[2],
				self.items[best_fit[3]]
			)

			# remove invalid item
			self.items.pop(best_fit[3])

			sol.sort()

	def area_first(self, sol: Bpp2dSol):
		while len(self.items) != 0:
			if len(sol.packs) == 0 or sol.packs[-1].used != 0:
				sol.open_new_bin(self.inst.bin_)

			best_fits = []
			available = 0
			for bin_id, pack in enumerate(sol.packs):
				available += pack.bin_.area - pack.used - pack.waste
				best_fit = None
				while best_fit is None and pack.skyline.is_empty() is False:
					i, x1, x2, depth = pack.skyline.lowest_segments()
					h1 = pack.skyline.h1(i)
					h2 = pack.skyline.h2(i)
					width = x2 - x1 + 1

					for index, item in enumerate(self.items):
						if item.width <= width and item.height <= depth:
							b1 = item.width == width
							b2 = item.height == h1
							b3 = item.height == h2
							fitness = b1 + (b2 or b3) + (b1 and b2 and b3) + item.area / available
							if best_fit is None or fitness >= best_fit[4]:
								y1 = pack.bin_.height - depth
								# if b3 or (not b2 and h2 > h1):
								# 	best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								# else:
								# 	best_fit = (bin_id, x1, y1, index, fitness)

								if b2 and not b3:
									best_fit = (bin_id, x1, y1, index, fitness)
								elif b3 and not b2:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								elif random.random() < 0.5:
									best_fit = (bin_id, x1, y1, index, fitness)
								else:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
					if best_fit is None:
						pack.record_skylines.append((pack.skyline.clone(),
						                             len(pack.placements) - 1,
						                             pack.used,
						                             pack.waste))
						pack.waste += min(h1, h2) * width
						pack.skyline.remove_wasted(i)
				if best_fit is not None:
					best_fits.append(best_fit)
			assert len(best_fits) != 0
			best_fit = max(best_fits, key=lambda this: this[4])
			sol.packs[best_fit[0]].place_item(
				best_fit[1],
				best_fit[2],
				self.items[best_fit[3]]
			)

			# remove invalid item
			self.items.pop(best_fit[3])

			sol.sort()

	def random_choose(self, sol: Bpp2dSol):
		while len(self.items) != 0:
			if len(sol.packs) == 0 or sol.packs[-1].used != 0:
				sol.open_new_bin(self.inst.bin_)

			best_fits = []
			available = 0
			for bin_id, pack in enumerate(sol.packs):
				available += pack.bin_.area - pack.used - pack.waste
				best_fit = None
				while best_fit is None and pack.skyline.is_empty() is False:
					i, x1, x2, depth = pack.skyline.lowest_segments()
					h1 = pack.skyline.h1(i)
					h2 = pack.skyline.h2(i)
					width = x2 - x1 + 1

					for index, item in enumerate(self.items):
						if item.width <= width and item.height <= depth:
							gap_h1 = abs(h1 - item.height)
							gap_h2 = abs(h2 - item.height)
							fitness = 1 / (min(gap_h1, gap_h2) + 1) + 1 / abs(width - item.width + 1)
							if best_fit is None or fitness >= best_fit[4]:
								y1 = pack.bin_.height - depth
								# if item.height == h2 or (item.height != h1 and h2 > h1):
								# 	best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								# else:
								# 	best_fit = (bin_id, x1, y1, index, fitness)
								b2 = (item.height == h1)
								b3 = (item.height == h2)
								if b2 and not b3:
									best_fit = (bin_id, x1, y1, index, fitness)
								elif b3 and not b2:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								elif random.random() < 0.5:
									best_fit = (bin_id, x1, y1, index, fitness)
								else:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
					if best_fit is None:
						pack.record_skylines.append((pack.skyline.clone(),
						                             len(pack.placements) - 1,
						                             pack.used,
						                             pack.waste))
						pack.waste += min(h1, h2) * width
						pack.skyline.remove_wasted(i)
				if best_fit is not None:
					best_fits.append(best_fit)
			assert len(best_fits) != 0
			best_fit = best_fits[int(random.random() * len(best_fits))]
			sol.packs[best_fit[0]].place_item(
				best_fit[1],
				best_fit[2],
				self.items[best_fit[3]]
			)

			# remove invalid item
			self.items.pop(best_fit[3])

			sol.sort()

	def bin_first(self, sol: Bpp2dSol):
		while len(self.items) != 0:
			if len(sol.packs) == 0 or sol.packs[-1].used != 0:
				sol.open_new_bin(self.inst.bin_)

			best_fits = []
			available = 0
			for bin_id, pack in enumerate(sol.packs):
				available += pack.bin_.area - pack.used - pack.waste
				best_fit = None
				while best_fit is None and pack.skyline.is_empty() is False:
					i, x1, x2, depth = pack.skyline.lowest_segments()
					h1 = pack.skyline.h1(i)
					h2 = pack.skyline.h2(i)
					width = x2 - x1 + 1

					for index, item in enumerate(self.items):
						if item.width <= width and item.height <= depth:
							b1 = (item.width == width)
							b2 = (item.height == h1)
							b3 = (item.height == h2)
							fitness = b1 + (b2 or b3) + (b1 and b2 and b3) + 1 / (bin_id + 1)
							if best_fit is None or fitness >= best_fit[4]:
								y1 = pack.bin_.height - depth
								# if b3 or (not b2 and h2 > h1):
								# 	best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								# else:
								# 	best_fit = (bin_id, x1, y1, index, fitness)
								if b2 and not b3:
									best_fit = (bin_id, x1, y1, index, fitness)
								elif b3 and not b2:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								elif random.random() < 0.5:
									best_fit = (bin_id, x1, y1, index, fitness)
								else:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
					if best_fit is None:
						pack.record_skylines.append((pack.skyline.clone(),
						                             len(pack.placements) - 1,
						                             pack.used,
						                             pack.waste))
						pack.waste += min(h1, h2) * width
						pack.skyline.remove_wasted(i)
				if best_fit is not None:
					best_fits.append(best_fit)
			if len(best_fits) == 0:
				continue
			best_fit = max(best_fits, key=lambda this: this[4])
			sol.packs[best_fit[0]].place_item(
				best_fit[1],
				best_fit[2],
				self.items[best_fit[3]]
			)

			# remove invalid item
			self.items.pop(best_fit[3])

			sol.sort()

	def random_dropout(self, sol: Bpp2dSol):
		while len(self.items) != 0:
			if len(sol.packs) == 0 or sol.packs[-1].used != 0:
				sol.open_new_bin(self.inst.bin_)

			best_fits = []
			available = 0
			for bin_id, pack in enumerate(sol.packs):

				available += pack.bin_.area - pack.used - pack.waste
				best_fit = None
				while best_fit is None and pack.skyline.is_empty() is False:
					i, x1, x2, depth = pack.skyline.lowest_segments()
					h1 = pack.skyline.h1(i)
					h2 = pack.skyline.h2(i)
					width = x2 - x1 + 1

					for index, item in enumerate(self.items):

						if item.width <= width and item.height <= depth:
							gap_width = abs(width - item.width)
							gap_h1 = abs(h1 - item.height)
							gap_h2 = abs(h2 - item.height)
							fitness = 1 / (min(gap_h1, gap_h2) + 1) + 1 / (gap_width + 1)
							if best_fit is None or fitness >= best_fit[4]:
								y1 = pack.bin_.height - depth
								b2 = (item.height == h1)
								b3 = (item.height == h2)
								# if b3 or (not b2 and h2 > h1):
								# 	best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								# else:
								# 	best_fit = (bin_id, x1, y1, index, fitness)
								if b2 and not b3:
									best_fit = (bin_id, x1, y1, index, fitness)
								elif b3 and not b2:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
								elif random.random() < 0.5:
									best_fit = (bin_id, x1, y1, index, fitness)
								else:
									best_fit = (bin_id, x2 - item.width + 1, y1, index, fitness)
					if best_fit is None:
						pack.record_skylines.append((pack.skyline.clone(),
						                             len(pack.placements) - 1,
						                             pack.used,
						                             pack.waste))
						pack.waste += min(h1, h2) * width
						pack.skyline.remove_wasted(i)

				if best_fit is not None:
					best_fits.append(best_fit)

			if len(best_fits) == 0:
				continue
			best_fit = max(best_fits, key=lambda this: this[4])
			sol.packs[best_fit[0]].place_item(
				best_fit[1],
				best_fit[2],
				self.items[best_fit[3]]
			)

			# remove invalid item
			self.items.pop(best_fit[3])

			sol.sort()

	def rebot(self, sol: Bpp2dSol):
		if len(sol.packs) > 1:
			avg_util = 0
			for pack in sol.packs[:-1]:
				avg_util += pack.used / pack.bin_.area
			avg_util /= len(sol.packs) - 1

			removal = []
			for index, pack in enumerate(sol.packs[:-1]):
				if pack.pre_locate is True:
					continue
				p = random.random()
				util = pack.used / pack.bin_.area
				if (p < 1 - util) or (util < avg_util and p < 0.3) or (util > avg_util and p < 0.1):
					for placement in pack.placements:
						self.items.append(placement.item)
					removal.append(index)

			for i in range(0, len(removal)):
				sol.packs.pop(removal[-(i + 1)])

		# remove the last bin
		if sol.packs[-1].pre_locate is False:
			for placement in sol.packs[-1].placements:
				self.items.append(placement.item)
			sol.packs.pop()

		# randomly back to the skyline based on their utilization
		if len(sol.packs) > 0:
			for pack in sol.packs:
				if len(pack.record_skylines) == 0:
					continue
				rate_sum = 0
				for record_skyline in pack.record_skylines:
					rate = record_skyline[2] / (record_skyline[2] + record_skyline[3]) - 0.3
					rate_sum += rate

				for skyline_index, record_skyline in enumerate(pack.record_skylines):
					p = random.random()
					rate = record_skyline[2] / (record_skyline[2] + record_skyline[3]) - 0.3

					if p < rate / rate_sum:
						skyline, last_place_index, used, waste = record_skyline
						pack.skyline = skyline
						pack.record_skylines = pack.record_skylines[:skyline_index]
						pack.used = used
						pack.waste = waste

						for placement in pack.placements[last_place_index + 1:]:
							self.items.append(placement.item)

						pack.placements = pack.placements[:last_place_index + 1]
						break
		if len(sol.packs) != 0:
			sol.sort()

	def local_search(self, sol: Bpp2dSol) -> Bpp2dSol:
		best_sol = sol.clone()
		non_improve = 0

		while non_improve < self.iter_limit_localsearch and time.time() - self.time_start < self.time_limit:
			if best_sol.obj() == self.inst.lower_bound:
				break

			self.rebot(sol)
			temp_items = self.items.copy()
			temp1_sol = sol.clone()
			temp2_sol = sol.clone()
			temp3_sol = sol.clone()
			# temp4_sol = sol.clone()

			self.iter_FA += 1
			self.area_first(temp1_sol)

			self.items = temp_items.copy()
			self.iter_RC += 1
			self.random_choose(temp2_sol)

			self.items = temp_items.copy()
			self.iter_FB += 1
			self.bin_first(temp3_sol)

			# self.items = temp_items.copy()
			# self.iter_RD += 1
			# self.random_dropout(temp4_sol)

			util1 = temp1_sol.util()
			util2 = temp2_sol.util()
			util3 = temp3_sol.util()
			# util4 = temp4_sol.util()

			if util1 >= util2 and util1 >= util3:  # and util1 >= util4:
				self.impr_FA += 1
				sol = temp1_sol
			elif util2 >= util1 and util2 >= util3:  # and util2 >= util4:
				self.impr_RC += 1
				sol = temp2_sol
			else:  # if util3 >= util1 and util3 >= util2 and util3 >= util4:
				self.impr_FB += 1
				sol = temp3_sol
			# else:
			# 	self.impr_RD += 1
			# 	sol = temp4_sol

			if sol.util() > best_sol.util():
				print('\titerator-> ' + str(self.total_iter) + '\tobj->\t' + str(sol.obj()) + '\tutil->\t' + str(
					int(sol.util() * 10000) / 100) + \
				      '%\ttime->\t' + str(time.time() - self.time_start) + 's')
				best_sol = sol.clone()
				non_improve = 0
			else:
				non_improve += 1
			self.total_iter += 1
		return best_sol

	def UCT(self, sol: Bpp2dSol) -> Bpp2dSol:
		best_sol = sol.clone()

		non_improve = 0

		while non_improve < self.iter_limit_UCT and time.time() - self.time_start < 2 * self.time_limit:
			if best_sol.obj() == self.inst.lower_bound:
				break

			self.rebot(sol)

			uct_FA = self.impr_FA / self.iter_FA + 0.3 * math.sqrt(math.log(self.total_iter) / self.iter_FA)
			uct_FB = self.impr_FB / self.iter_FB + 0.3 * math.sqrt(math.log(self.total_iter) / self.iter_FB)
			# uct_RD = self.impr_RD / self.iter_RD + 0.3*math.sqrt(math.log(self.total_iter) / self.iter_RD)
			uct_RC = self.impr_RC / self.iter_RC + 0.3 * math.sqrt(math.log(self.total_iter) / self.iter_RC)

			uct_sum = uct_FA + uct_FB + uct_RC  # + uct_RD
			p_FA = uct_FA / uct_sum
			p_FB = uct_FB / uct_sum
			p_RC = uct_RC / uct_sum
			# p_RD = uct_RD/uct_sum

			p = random.random()
			if p < p_FA:
				choice = 0
				self.iter_FA += 1
				self.area_first(sol)
			elif p_FA <= p and p < p_FA + p_RC:
				choice = 1
				self.iter_RC += 1
				self.random_choose(sol)
			else:  # if p_FA + p_RC <= p and p <= p_FA + p_FB + p_RC:
				choice = 2
				self.iter_FB += 1
				self.bin_first(sol)
			# else:
			# 	choice = 3
			# 	self.iter_RD += 1
			# 	self.random_dropout(sol)

			if sol.util() > best_sol.util():
				match choice:
					case 0:
						self.impr_FA += 1
					case 1:
						self.impr_RC += 1
					case 2:
						self.impr_FB += 1
					# case 3:
					# 	self.impr_RD += 1
				print('\titerator-> ' + str(self.total_iter) + '\tobj->\t' + str(sol.obj()) + '\tutil->\t' + str(
					int(sol.util() * 10000) / 100) + \
				      '%\ttime->\t' + str(time.time() - self.time_start) + 's')
				best_sol = sol.clone()
				non_improve = 0
			else:
				non_improve += 1
			self.total_iter += 1

			if self.total_iter % 1000 == 0:
				print('\titerator-> ' + str(self.total_iter) + '\tobj->\t' + str(sol.obj()) + '\tutil->\t' + str(
					int(sol.util() * 10000) / 100) + \
				      '%\ttime->\t' + str(time.time() - self.time_start) + 's')
		return best_sol
