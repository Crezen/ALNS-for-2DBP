#include "algorithm/algo.hpp"

int main() {
    double t = timeGetTime();
    std::cout<<"AlgoParam run"<<std::endl;
    AlgoParam algo_param(
            "2dbpp", //problem_id
            "D:\\Work\\2DPacking\\2dpacking_Cpp\\problem\\2dbpp\\data", //path_data
            "D:\\Work\\2DPacking\\2dpacking_Cpp\\result\\2dbpp", //path_result
            "class", //instance_id_prefix
            ".2bp", //instance_id_ext
            "localhost", //server
            "alns", //algorithm_id
            20, //time_limit
            100, //iter_limit_localSearch
            300, //iter_limit_UCT
            15, //random_seed
            1 //threads
            );
    run(algo_param);
    std::cout<<(timeGetTime() - t) / 1000.0<<"s"<<std::endl;
    return 0;
}