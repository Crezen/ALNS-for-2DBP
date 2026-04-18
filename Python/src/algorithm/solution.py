from __future__ import annotations
from collections import namedtuple


Bin2d = namedtuple('Bin2d', ['width', 'height', 'area'])
Item2d = namedtuple('Item2d', ['width', 'height', 'area'])
Bpp2d = namedtuple('Bpp2d', ['instance_id', 'item_count', 'bin_', 'items', 'lower_bound'])
Placement = namedtuple('Placement', ['item', 'x1', 'y1'])


class Skyline:
	def __init__(self):
		self.segments = []

	@staticmethod
	def new(bin_: Bin2d):
		skyline = Skyline()
		skyline.segments = [[0, bin_.width - 1, bin_.height]]
		return skyline
	
	def clone(self) -> Skyline:
		skyline = Skyline()
		for i in self.segments:
			skyline.segments.append(i.copy())
		return skyline

	def lowest_segments(self) -> list[int, int, int, int]:
		assert len(self.segments) != 0
		[index, x1, x2, depth] = [0, 0, 0, 0]
		for (i, segment) in enumerate(self.segments):
			if segment[2] > depth or (segment[2] == depth and segment[1] < x1):
				[index, x1, x2, depth] = [i, segment[0], segment[1], segment[2]]

		return [index, x1, x2, depth]

	def h1(self, i: int) -> int:
		if i == 0:
			return self.segments[0][2]
		else:
			assert self.segments[i - 1][2] < self.segments[i][2]
			return self.segments[i][2] - self.segments[i - 1][2]

	def h2(self, i: int) -> int:
		if i+1 == len(self.segments):
			return self.segments[i][2]
		else:
			return self.segments[i][2] - self.segments[i + 1][2]

	def remove_wasted(self, i: int):
		d = 0
		if i >= 1:
			d = max(d, self.segments[i - 1][2])
		if i + 1 < len(self.segments):
			d = max(d, self.segments[i + 1][2])
		self.segments[i][2] = d
		self.attempt_merge(i)

	def attempt_merge(self, i: int):
		if i + 1 < len(self.segments) and self.segments[i][2] == self.segments[i + 1][2]:
			self.segments[i][1] = self.segments[i + 1][1]
			self.segments.pop(i + 1)
		if i >= 1 and self.segments[i][2] == self.segments[i - 1][2]:
			self.segments[i - 1][1] = self.segments[i][1]
			self.segments.pop(i)

	def pack(self, col: int, w: int, h: int):
		[i, x1, x2, depth] = [0, 0, 0, 0]
		for index, segment in enumerate(self.segments):
			if segment[1] >= col:
				[i, x1, x2, depth] = [index, segment[0], segment[1], segment[2]]
				break
		if x2 - x1 + 1 == w:
			self.segments[i][2] -= h
		else:
			new_segment = [col, col + w - 1, depth - h]
			if col == x1:
				self.segments.insert(i, new_segment)
				self.segments[i + 1][0] = col + w
			else:
				self.segments.insert(i + 1, new_segment)
				self.segments[i][1] = col - 1
		self.attempt_merge(i)

	def is_empty(self) -> bool:
		return len(self.segments) == 1 and self.segments[0][2] == 0


class Bin2dPack:
	def __init__(self,
	             bin_: Bin2d,
	             skyline: Skyline,
		     	 record_skylines: list[tuple(Skyline, int, int, int)],	# tuple(recorded skyline, last_place_index, used, waste)
	             placements: list[Placement],
	             used: int,
	             waste: int):
		self.bin_ = bin_
		self.skyline = skyline
		self.record_skylines = record_skylines
		self.placements = placements
		self.used = used
		self.waste = waste
		self.pre_locate = False

	def clone(self) -> Bin2dPack:
		pack = Bin2dPack(bin_=self.bin_,
		   				 skyline=self.skyline.clone(),
						 record_skylines=self.record_skylines.copy(),
						 placements=self.placements.copy(),
						 used=self.used,
						 waste=self.waste)
		
		pack.pre_locate = self.pre_locate
		
		return pack

	def to_dict(self) -> dict:
		placements_list = []
		for placement in self.placements:
			placements_list.append({
				"w": placement.item.width,
				"h": placement.item.height,
				"x1": placement.x1,
				"y1": placement.y1
			})
		dic = {"bin": self.bin_._asdict(),
		       "skyline": self.skyline.__dict__,
		       "placements": placements_list,
		       "used": self.used,
		       "waste": self.waste
		       }
		return dic

	@staticmethod
	def new(bin_: Bin2d) -> Bin2dPack:
		binpack = Bin2dPack(bin_=bin_,
		                    skyline=Skyline.new(bin_),
				    		record_skylines=[],
		                    placements=[],
		                    used=0,
		                    waste=0)
		return binpack

	def place_item(self, x1: int, y1: int, item: Item2d):
		p = Placement(item,
		              x1=x1,
		              y1=y1)
		self.skyline.pack(x1, item.width, item.height)
		self.placements.append(p)
		self.used += item.area


class Bpp2dSol:
	def __init__(self, instance_id: str):
		self.instance_id = instance_id
		self.packs = []  # list[Bin2dPack]

	def clone(self) -> Bpp2dSol:
		sol = Bpp2dSol(self.instance_id)
		for pack in self.packs:
			sol.packs.append(pack.clone())
		return sol

	def obj(self) -> int:
		return len(self.packs)

	def util(self) -> float:
		used = 0
		for pack in self.packs:
			used += pack.used
		
		n = len(self.packs)
		if n > 1:
			n -= 1
			used -= self.packs[-1].used
		return used / (n * self.packs[0].bin_.area)

	def open_new_bin(self, bin_: Bin2d):
		pack = Bin2dPack.new(bin_)
		self.packs.append(pack)

	def sort(self):
		area = self.packs[0].bin_.area
		self.packs.sort(key=lambda this: area - this.used)
		while len(self.packs) != 0 and len(self.packs[-1].placements) == 0:
			self.packs.pop()

	def to_dict(self) -> dict:
		packs_list = []
		for pack in self.packs:
			packs_list.append(pack.to_dict())
		return {"instance_id": self.instance_id, "packs": packs_list}

	def write_html(self, path: str):
		with open(path + "head.html", 'r') as file:
			content1 = file.read()
		with open(path + "tail.html", 'r') as file:
			content2 = file.read()
		json = str(self.to_dict())
		with open(path + "alns\\" + self.instance_id + ".html", 'w+') as file:
			file.write(content1 + "\r\n\t var json=")
			file.write(json)
			file.write("; \r\n " + content2)

