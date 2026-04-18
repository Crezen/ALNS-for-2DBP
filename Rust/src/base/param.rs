#[derive(Debug)]
pub struct AlgoParam {
    pub problem_id: String,
    pub path_data: String,
    pub path_result: String,
    pub instance_id_prefix: String,
    pub instance_id_ext: String,
    pub server: String,
    pub algorithm_id: String,
    pub time_limit: u32,
    pub random_seed: i32,
    pub threads: u32,
}

pub const EPS: f64 = 1.0e-6;
