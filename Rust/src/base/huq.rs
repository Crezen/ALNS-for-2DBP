use crate::base::param::AlgoParam;
use std::fs;
use std::path::Path;

pub fn fetch_filenames(param: &AlgoParam) -> Vec<String> {
    let mut file_paths: Vec<String> = Vec::new();
    let mut pathnames: Vec<String> = Vec::new();
    pathnames.push(param.path_data.clone());
    while !pathnames.is_empty() {
        let pathname = pathnames.pop().unwrap();
        let meta = fs::metadata(&pathname).unwrap();
        if meta.is_dir() {
            let paths = fs::read_dir(&pathname).unwrap();
            for p in paths.into_iter() {
                let path = p.unwrap().path().to_str().unwrap().to_string();
                pathnames.push(path);
            }
        } else if meta.is_file() {
            let filename = Path::new(&pathname)
                .file_name()
                .unwrap()
                .to_str()
                .unwrap()
                .to_string();
            if filename.starts_with(&param.instance_id_prefix)
                && filename.ends_with(&param.instance_id_ext)
            {
                file_paths.push(pathname.clone());
            }
        }
    }
    file_paths.sort();
    file_paths
}
