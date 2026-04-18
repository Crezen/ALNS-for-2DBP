use std::{time::Instant, option};

use super::{
    bpp2d::{Bpp2d, Rectangle},
    bpp2d_sol::{Bin2dPack, Bpp2dSol, Placement},
};

#[derive(Debug)]
pub struct PackOption {
    pub bin_id: usize,
    pub x1: usize,
    pub y1: usize,
    pub r: Rectangle,
    pub fitness: f64,
}

#[derive(Default)]
pub struct Heuristic {
    pub time: f64,
    pub rectangles: Vec<Rectangle>,
}

impl Heuristic {
    pub fn run(&mut self, inst: &Bpp2d) -> Bpp2dSol {
        let now = Instant::now();
        self.prepare(inst);
        let sol = self.construct(inst);
        println!("{}  {:?}", inst.id, sol.obj());
        sol.write_html();
        self.time = now.elapsed().as_secs_f64();
        sol
    }

    pub fn prepare(&mut self, inst: &Bpp2d) {
        let mut items_sorted_h = inst.items.clone();
        items_sorted_h.sort_by_key(|x| inst.bin.height - x.height);

        // println!("{:?}", items_sorted_h);
        let mut rectangles: Vec<Rectangle> = Vec::new();
        let mut i = 0;
        while i < items_sorted_h.len() {
            let h = items_sorted_h[i].height;
            let mut j = i + 1;
            while j < items_sorted_h.len() && h == items_sorted_h[j].height {
                j += 1;
            }
            let mut v = Rectangle::gen_along_w(&items_sorted_h[i..j], inst.bin.width);
            rectangles.append(&mut v);
            i = j;
        }

        // rectangles.sort_by_key(|x| inst.bin.width - x.w);
        // let mut s: Vec<Rectangle> = Vec::new();
        // let mut i = 0;
        // while i + 1 < rectangles.len() {
        //     let w = rectangles[i].w;
        //     let mut j = i + 1;
        //     while j < rectangles.len() && w == rectangles[j].w {
        //         j += 1;
        //     }
        //     if i + 1 < j {
        //         let mut v = Rectangle::gen_along_h(&rectangles[i..j], inst.bin.height);
        //         v.retain(|x| x.h <= inst.bin.height);
        //         s.append(&mut v);
        //     }
        //     i = j;
        // }
        // rectangles.append(&mut s);

        rectangles.sort_by_key(|x| inst.bin.area - x.area);
        // for r in rectangles.iter() {
        //     println!("{:?}", r);
        // }
    }

    pub fn find_best_pack_option(
        &self,
        bin_id: usize,
        pack: &Bin2dPack,
        rectangles: &[Rectangle],
        total_used_area: usize,
    ) -> Option<PackOption> {
        let (i, x1, x2, depth) = pack.skyline.lowest_segment();
        // println!(" {}  {:?}  {}", bin_id, pack.skyline, i);
        let h1 = pack.skyline.h1(i);
        let h2 = pack.skyline.h2(i);
        let width = x2 - x1 + 1;
        // let mut options: Vec<PackOption> = Vec::new();
        let mut op : Option<PackOption> = None;
        
        for r in rectangles.iter() {
            if r.w <= width && r.h <= depth {
                let mut fitness = 0.0;
                if r.h == h1 || r.h == h2 {
                    fitness += 1.0;
                }
                if r.w == width {
                    fitness += 1.0;
                    if h1 == h2 && r.h == h1 {
                        fitness += 1.0;
                    }
                }
                // fitness += 1.0 * item.area as f64 / available as f64;
                fitness += 1.0 * r.area as f64 / total_used_area as f64 / (bin_id + 1) as f64;
                // match op.as_mut() {
                //     None =>
                // }
                if op == None || fitness > op.unwrap().fitness {
                    let y1 = pack.bin.height - depth;
                    let p = PackOption {
                        bin_id,
                        x1,
                        y1,
                        r: r.clone(),
                        fitness,
                    };
                    op.insert(p);
                }
                // if options.is_empty() || fitness >= options[0].fitness {
                //     let y1 = pack.bin.height - depth;
                //     options.push(PackOption {
                //         bin_id,
                //         x1,
                //         y1,
                //         r: r.clone(),
                //         fitness,
                //     });
                // }
            }
        }
        op
        // options.last().as_ref()
        // if options.is_empty() {
        //     None
        // } else {
        //     Some(options.last().unwrap().to_owned())
        // }
    }

    pub fn construct(&self, inst: &Bpp2d) -> Bpp2dSol {
        let mut sol = Bpp2dSol::new(&inst.id);

        let mut rectangles = self.rectangles.clone();
        while !rectangles.is_empty() {
            if sol.packs.is_empty() || !sol.packs.last().unwrap().placements.is_empty() {
                sol.open_new_bin(&inst.bin);
                log::trace!(
                    "open new bin {} {:?}",
                    sol.packs.len(),
                    sol.packs.last().unwrap().skyline
                );
            }

            let mut options: Vec<PackOption> = Vec::new();
            let mut available = 0;
            for (bin_id, pack) in sol.packs.iter_mut().enumerate() {
                available += pack.bin.area - pack.used - pack.waste;
                let mut op: Option<PackOption> = None;
                while op.is_none() && !pack.skyline.is_empty() {
                    let (i, x1, x2, depth) = pack.skyline.lowest_segment();
                    // println!(" {}  {:?}  {}", bin_id, pack.skyline, i);
                    let h1 = pack.skyline.h1(i);
                    let h2 = pack.skyline.h2(i);
                    let width = x2 - x1 + 1;
                    for r in rectangles.iter() {
                        if r.w <= width && r.h <= depth {
                            let mut fitness = 0.0;
                            if r.h == h1 || r.h == h2 {
                                fitness += 1.0;
                            }
                            if r.w == width {
                                fitness += 1.0;
                                if h1 == h2 && r.h == h1 {
                                    fitness += 1.0;
                                }
                            }
                            // fitness += 1.0 * item.area as f64 / available as f64;
                            fitness += 1.0 * r.area as f64 / available as f64 / (bin_id + 1) as f64;
                            if op.is_none() || fitness >= op.unwrap().fitness {
                                let y1 = pack.bin.height - depth;
                                op = Some(PackOption {
                                    bin_id,
                                    x1,
                                    y1,
                                    r: r.clone(),
                                    fitness,
                                });
                            }
                        }
                    }
                    if op.is_none() {
                        pack.waste += h1.min(h2) * width;
                        pack.skyline.remove_wasted(i);
                    }
                }
                if op.is_some() {
                    options.push(op.unwrap());
                }
            }

            // place retangle
            assert!(!options.is_empty());
            let option = options
                .iter()
                .max_by(|x, y| x.fitness.total_cmp(&y.fitness))
                .unwrap();
            sol.packs[option.bin_id].place_rectangle(
                option.bin_id,
                option.x1,
                option.y1,
                &option.r,
            );

            // // remove invalid rectangle
            // rectangles.retain(|x| x.block.iter().cou)
            // let (i, _) = rectangles
            //     .iter()
            //     .enumerate()
            //     .find(|x| x.1.w == option.placement.w && x.1.h == option.placement.h)
            //     .unwrap();
            // rectangles.swap_remove(i);

            // log::trace!(
            //     "bin {}  {:?}  {:?}",
            //     option.placement.bin_id,
            //     option,
            //     sol.packs[option.placement.bin_id].skyline
            // );

            // sol.sort();
        }
        sol.sort();
        sol
    }
}
