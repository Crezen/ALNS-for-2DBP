use std::{fmt::format, fs};

use serde::Serialize;

use super::bpp2d::{Bin2d, Rectangle, Item2d};

#[derive(Debug, Clone, Serialize)]
pub struct Placement {
    pub bin_id: usize,
    pub w: usize,
    pub h: usize,
    pub x1: usize,
    pub y1: usize,
}

#[derive(Debug, Serialize)]
pub struct Skyline {
    pub segments: Vec<(usize, usize, usize)>, // (x1, x2, depth = H - height)
}

impl Skyline {
    pub fn new(bin: &Bin2d) -> Skyline {
        let segments = vec![(0, bin.width - 1, bin.height)];
        Self { segments }
    }

    pub fn lowest_segment(&self) -> (usize, usize, usize, usize) {
        assert!(!self.segments.is_empty());
        let (i, &(x1, x2, depth)) = self
            .segments
            .iter()
            .enumerate()
            .max_by_key(|x| x.1 .2)
            .unwrap();
        (i, x1, x2, depth)
    }

    pub fn h1(&self, i: usize) -> usize {
        if i == 0 {
            self.segments[0].2
        } else {
            assert!(self.segments[i - 1].2 < self.segments[i].2);
            self.segments[i].2 - self.segments[i - 1].2
        }
    }

    pub fn h2(&self, i: usize) -> usize {
        if i + 1 == self.segments.len() {
            self.segments[i].2
        } else {
            self.segments[i].2 - self.segments[i + 1].2
        }
    }

    pub fn remove_wasted(&mut self, i: usize) {
        let mut d = 0;
        if i >= 1 {
            d = d.max(self.segments[i - 1].2);
        }
        if i + 1 < self.segments.len() {
            d = d.max(self.segments[i + 1].2);
        }
        self.segments[i].2 = d;
        self.attempt_merge(i);
    }

    fn attempt_merge(&mut self, i: usize) {
        if i + 1 < self.segments.len() && self.segments[i].2 == self.segments[i + 1].2 {
            self.segments[i].1 = self.segments[i + 1].1;
            self.segments.remove(i + 1);
        }
        if i >= 1 && self.segments[i - 1].2 == self.segments[i].2 {
            self.segments[i - 1].1 = self.segments[i].1;
            self.segments.remove(i);
        }
    }

    pub fn pack(&mut self, col:usize, w: usize, h: usize) {
        let (i, &(x1, x2, depth)) = self
            .segments
            .iter()
            .enumerate()
            .find(|&x| x.1 .0 == col)
            .unwrap();
        if x2 - x1 + 1 == w {
            self.segments[i].2 -= h;
        } else {
            self.segments.insert(i + 1, (x1 + w, x2, depth));
            self.segments[i].1 = x1 + w - 1;
            self.segments[i].2 -= h;
        }
        self.attempt_merge(i);
    }

    pub fn is_empty(&self) -> bool {
        self.segments.len() == 1 && self.segments.last().unwrap().2 == 0
    }
}

#[derive(Debug, Serialize)]
pub struct Bin2dPack {
    pub bin: Bin2d,
    pub skyline: Skyline,
    pub placements: Vec<Placement>,
    pub used: usize,
    pub waste: usize,
}

impl Bin2dPack {
    pub fn new(bin: &Bin2d) -> Bin2dPack {
        Bin2dPack {
            bin: bin.clone(),
            skyline: Skyline::new(bin),
            placements: Vec::new(),
            used: 0,
            waste: 0,
        }
    }

    pub fn place_rectangle(&mut self, bin_id:usize, x1: usize, y1:usize, r: &Rectangle){
        self.skyline.pack(x1, r.w, r.h);
        let mut x1= x1;
        for item in r.block.iter() {
            let p = Placement {
                bin_id,
                w: item.width,
                h: item.height,
                x1,
                y1,
            };
            self.placements.push(p);
            self.used += item.area; 
            x1 += item.width;
        }
        
    }

    pub fn place_item(&mut self, bin_id:usize, x1: usize, y1: usize, item: Item2d) {
        let p = Placement {
                bin_id,
                w: item.width,
                h: item.height,
                x1,
                y1,
            };
        self.skyline.pack(x1, item.width, item.height);
        self.placements.push(p);
        self.used += item.area;
    }
}

#[derive(Debug, Serialize)]
pub struct Bpp2dSol {
    pub instance_id: String,
    pub packs: Vec<Bin2dPack>,
}

impl Bpp2dSol {
    pub fn obj(&self) -> usize {
        self.packs.len()
    }

    pub fn new(instance_id: &String) -> Bpp2dSol {
        let instance_id = instance_id.clone();
        let packs: Vec<Bin2dPack> = Vec::new();
        Bpp2dSol { instance_id, packs }
    }

    pub fn open_new_bin(&mut self, bin: &Bin2d) {
        self.packs.push(Bin2dPack::new(bin));
    }

    pub fn sort(&mut self) {
        let area = self.packs[0].bin.area;
        self.packs.sort_by_key(|x| area - x.used);
        while !self.packs.is_empty() && self.packs.last().unwrap().placements.is_empty() {
            self.packs.pop();
        }
        for (i,pack) in self.packs.iter_mut().enumerate() {
            for p in pack.placements.iter_mut() {
                p.bin_id = i;
            }
        }
    }

    pub fn write_html(&self) {
        let content1 = fs::read_to_string("result/2dbpp/head.html").unwrap();
        let content2 = fs::read_to_string("result/2dbpp/tail.html").unwrap();
        let json = serde_json::to_string(&self).unwrap();
        fs::write(
            format!("result/2dbpp/alns/{}.html", self.instance_id),
            format!("{}\r\n\t var json={}; \r\n {}", content1, json, content2),
        )
        .expect("write html");
    }
}
