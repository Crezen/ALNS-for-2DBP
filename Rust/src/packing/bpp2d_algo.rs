use crate::base::huq;
use crate::base::param::AlgoParam;
use crate::packing::bpp2d::{Bin2d, Bpp2d, Item2d};
use crate::packing::bpp2d_heuristic::{self, Heuristic};
use std::fs::{self, OpenOptions};
use std::io::Write;

pub fn run() {
    let param = AlgoParam {
        problem_id: String::from("2dbpp"),
        path_data: String::from("problem/2dbpp/data"),
        path_result: String::from("result/2dbpp"),
        instance_id_prefix: String::from("Class_"),
        instance_id_ext: String::from(".2bp"),
        server: String::from("localhost"),
        algorithm_id: String::from("alns"),
        time_limit: 600,
        random_seed: 3,
        threads: 1,
    };
    env_logger::init();

    // let test_prefix = "cl01_20_01";
    let test_prefix = "cl10_100_";

    log::trace!("{:?}", param);
    prepare_io(&param);
    let paths = huq::fetch_filenames(&param);
    for p in paths.iter() {
        log::trace!("{}", p);
    }
    let mut total_ub = 0;
    let instances = read_dataset(paths);
    for inst in instances.iter() {
        if inst.id.starts_with(test_prefix) {
            log::trace!("instance {} ", inst.id);
            println!("instance {}  {:?}", inst.id, inst.multi_identical_items);
            let mut heu = Heuristic::default();
            let sol = heu.run(inst);
            total_ub += sol.obj();

            let mut csv = fs::OpenOptions::new()
                .append(true)
                .open(format!("{}/{}.csv", param.path_result, param.algorithm_id))
                .unwrap();
            csv.write_all(format!(
                "{},{},{},{},{},{},,{},,{}\r\n",
                inst.id,
                inst.bin.width,
                inst.bin.height,
                inst.n,
                param.algorithm_id,
                param.time_limit,
                sol.obj(),
                heu.time
            ).as_bytes()).expect("write csv");
        }
    }
    println!("{}  total_ub = {}", test_prefix, total_ub);
}

fn read_dataset(paths: Vec<String>) -> Vec<Bpp2d> {
    let mut instances: Vec<Bpp2d> = Vec::new();
    for path in paths.iter() {
        let contents = fs::read_to_string(path).unwrap();
        let mut p: Vec<String> = Vec::new();
        for (_, s) in contents.lines().enumerate() {
            if s.is_empty() {
                continue;
            }
            if !p.is_empty() && s.contains("PROBLEM CLASS") {
                let inst = parse_2dbpp(&p);
                instances.push(inst);
                p.clear();
            }
            p.push(s.to_string());
        }
        let inst = parse_2dbpp(&p);
        log::trace!("{:?}", inst);
        instances.push(inst);
    }
    instances
}

fn parse_2dbpp(p: &Vec<String>) -> Bpp2d {
    let mut q: Vec<String> = p
        .iter()
        .map(|s| {
            s.replace("PROBLEM CLASS", "")
                .replace("N. OF ITEMS", "")
                .replace("RELATIVE AND ABSOLUTE N. OF INSTANCE", "")
                .replace("HBIN,WBIN", "")
                .replace("H(I),W(I),I=1,...,N", "")
                .trim()
                .to_string()
        })
        .collect();
    let class = q[0].parse::<usize>().unwrap();
    let n = q[1].parse::<usize>().unwrap();
    let a: Vec<usize> = q[2]
        .split_whitespace()
        .map(|w| w.parse::<usize>().unwrap())
        .collect();
    let (rid, _) = (a[0], a[1]);
    let instance_id = format!("cl{:02}_{}_{:02}", class, n, rid);
    let a: Vec<usize> = q[3]
        .split_whitespace()
        .map(|w| w.parse::<usize>().unwrap())
        .collect();
    let bin = Bin2d {
        width: a[1],
        height: a[0],
        area: a[0] * a[1],
    };
    let mut items: Vec<Item2d> = Vec::new();
    for line in &q[4..] {
        let a: Vec<usize> = line
            .split_whitespace()
            .map(|w| w.parse::<usize>().unwrap())
            .collect();
        let item = Item2d {
            width: a[1],
            height: a[0],
            area: a[0] * a[1],
        };
        items.push(item);
    }
    Bpp2d::new(instance_id, n, bin, items)
}

fn prepare_io(param: &AlgoParam) {
    let path_result = format!("{}/{}", param.path_result, param.algorithm_id);
    fs::create_dir_all(&path_result).expect("create dir result/problem");
    let path_algo = param.path_result.clone() + "/" + param.algorithm_id.as_str();
    fs::create_dir_all(&path_algo).expect("create dir result/problem/algo");
    let csv = format!("{}/{}.csv", param.path_result, param.algorithm_id);
    fs::write(csv, "instance,W,H,#item,algo,time_limit,gap,ub,lb,time\r\n")
        .expect("write csv title");
}
