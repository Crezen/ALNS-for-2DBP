use rand_chacha::rand_core::block;
use serde::Serialize;

/**
 * 2dbpp - two dimensional bin pakcing problem
 *
 */

#[derive(Debug, Clone, Serialize)]
pub struct Bin2d {
    pub width: usize,
    pub height: usize,
    pub area: usize,
}

#[derive(Debug, Clone, Serialize)]
pub struct Item2d {
    pub width: usize,
    pub height: usize,
    pub area: usize,
}

#[derive(Debug, Clone)]
pub struct Rectangle {
    pub w: usize,
    pub h: usize,
    pub area: usize,
    pub block: Vec<Item2d>,
}

impl Rectangle {
    pub fn new(item: &Item2d) -> Rectangle {
        Rectangle {
            w: item.width,
            h: item.height,
            area: item.area,
            block: vec![item.clone()],
        }
    }

    pub fn same_w(&self) -> bool {
        self.block.len() > 1 && self.block[0].width == self.block[1].width
    }

    pub fn same_h(&self) -> bool {
        self.block.len() > 1 && self.block[0].height == self.block[1].height
    }

    pub fn gen_along_w(items: &[Item2d], bin_width: usize) -> Vec<Rectangle> {
        let mut rectangles: Vec<Rectangle> = Vec::new();
        let h = items[0].height;
        rectangles.push(Rectangle::new(&items[0]));
        if items.len() > 1 {
            for item in &items[1..] {
                assert!(h == item.height);
                let y = Rectangle::new(item);
                let mut v: Vec<Rectangle> = Vec::new();
                for x in rectangles.iter() {
                    if x.w + y.w <= bin_width {
                        let r = Rectangle::combine_along_w(x, &y);
                        v.push(r);
                    }
                }
                rectangles.append(&mut v);
                rectangles.push(y);
            }
        }
        // println!("items {:?}", items);
        // println!("rects {:?}", rectangles);
        rectangles
    }

    pub fn gen_along_h(s: &[Rectangle], bin_height: usize) -> Vec<Rectangle> {
        assert!(s.len() > 1);
        let mut rectangles: Vec<Rectangle> = Vec::new();
        let w = s[0].w;
        for (i, y) in s.iter().enumerate() {
            assert!(w == y.w);
            let mut v: Vec<Rectangle> = Vec::new();
            for x in rectangles.iter() {
                if x.h + y.h <= bin_height {
                    let r = Rectangle::combine_along_h(x, y);
                    v.push(r);
                }
            }
            rectangles.append(&mut v);
            for x in &s[..i] {
                if x.h + y.h <= bin_height {
                    let r = Rectangle::combine_along_h(x, y);
                    rectangles.push(r);
                }
            }
        }
        rectangles
    }

    pub fn combine_along_w(x: &Rectangle, y: &Rectangle) -> Rectangle {
        assert!(x.h == y.h);
        let mut block = x.block.clone();
        for item in y.block.iter() {
            block.push(item.clone());
        }
        Rectangle {
            w: x.w + y.w,
            h: x.h,
            area: x.area + y.area,
            block,
        }
    }
    pub fn combine_along_h(x: &Rectangle, y: &Rectangle) -> Rectangle {
        assert!(x.w == y.w);
        let mut block = x.block.clone();
        for item in y.block.iter() {
            block.push(item.clone());
        }
        Rectangle {
            w: x.w,
            h: x.h + y.h,
            area: x.area + y.area,
            block,
        }
    }
}

#[derive(Debug)]
pub struct Bpp2d {
    pub id: String,
    pub bin: Bin2d,
    pub n: usize,
    pub items: Vec<Item2d>,
    pub multi_identical_items: Vec<(Item2d, usize)>,
}

impl Bpp2d {
    pub fn new(id: String, n: usize, bin: Bin2d, items: Vec<Item2d>) -> Bpp2d {
        let mut items = items;
        items.sort_by_key(|x| bin.area - x.area);

        // group identical items
        let mut x: Vec<(Item2d, usize)> = Vec::new();
        for item in items.iter() {
            let a = x
                .iter_mut()
                .find(|t| t.0.width == item.width && t.0.height == item.height);
            match a {
                None => x.push((item.clone(), 1)),
                Some(t) => t.1 += 1,
            };
        }
        x.retain(|t| t.1 > 1);
        x.sort_by_key(|t| t.0.height);

        Bpp2d {
            id,
            bin,
            n,
            items,
            multi_identical_items: x,
        }
    }
    
}
