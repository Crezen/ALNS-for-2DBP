//
// Created by 寒蝉 on 2023-04-17.
//

#include "param.h"

AlgoParam::AlgoParam(const std::string& problem_id,
                     const std::string& path_data,
                     const std::string& path_result,
                     const std::string& instance_id_prefix,
                     const std::string& instance_id_ext,
                     const std::string& server,
                     const std::string& algorithm_id,
                     int time_limit,
                     int iter_limit_localSearch,
                     int iter_limit_UCT,
                     int random_seed,
                     int threads){
    this->problem_id = problem_id;
    this->path_data = path_data;
    this->path_result = path_result;
    this->instance_id_prefix = instance_id_prefix;
    this->instance_id_ext = instance_id_ext;
    this->server = server;
    this->algorithm_id = algorithm_id;
    this->time_limit = time_limit;
    this->iter_limit_localSearch = iter_limit_localSearch;
    this->iter_limit_UCT = iter_limit_UCT;
    this->random_seed = random_seed;
    this->threads = threads;
}

std::vector<std::string> AlgoParam::fetch_filename(const AlgoParam& params){
    std::vector<std::string> paths;
    std::filesystem::path dir_data = params.path_data;
    for (auto &p: std::filesystem::recursive_directory_iterator(dir_data)) {
        std::string pathname = p.path().string();
        if (p.path().extension() == ".2bp") {
            std::cout << pathname << std::endl;
            paths.emplace_back(pathname);
        }
    }

    return paths;
}


