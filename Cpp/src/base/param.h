//
// Created by 寒蝉 on 2023-04-17.
//

#ifndef INC_2DPACKING_CPP_PARAM_H
#define INC_2DPACKING_CPP_PARAM_H

#include <iostream>
#include <filesystem>
#include <vector>

class AlgoParam {
    public:
        std::string problem_id;
        std::string path_data;
        std::string path_result;
        std::string instance_id_prefix;
        std::string instance_id_ext;
        std::string server;
        std::string algorithm_id;
        int time_limit;
        int iter_limit_localSearch;
        int iter_limit_UCT;
        int random_seed;
        int threads;
        AlgoParam(const std::string& problem_id,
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
                int threads);

    static std::vector<std::string> fetch_filename(const AlgoParam& params);
};


#endif //INC_2DPACKING_CPP_PARAM_H
