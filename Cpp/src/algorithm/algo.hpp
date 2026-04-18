//
// Created by 寒蝉 on 2023-05-17.
//

#ifndef INC_2DPACKING_CPP_ALGO_HPP
#define INC_2DPACKING_CPP_ALGO_HPP

#include "heuristic.h"
#include <cmath>

void outputArray(const char *s, std::vector<int> &array);

std::vector<std::string> read_testset(const std::string &path);

std::pair<int, std::vector<Bpp2d>> read_dataset(const std::vector<std::string> &paths);

void run(const AlgoParam& algo_param){

    std::vector<std::string> paths = AlgoParam::fetch_filename(algo_param);
    auto [lower_bound, instances] = read_dataset(paths);

    // test_instances = read_testset(algo_param.path_data)
    unsigned int total_ub = 0;

    std::ofstream out(algo_param.path_result + "/" + algo_param.algorithm_id + ".csv", std::ofstream::out);
    out<<"instance,W,H,#item,algo,time_limit,ub,time"<<std::endl;
    out.close();

    std::vector<int> impr_FA = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    std::vector<int> impr_RD = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    std::vector<int> impr_RC = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    std::vector<int> impr_FB = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int index = 0;

    std::ofstream app(algo_param.path_result + "/" + algo_param.algorithm_id + ".csv", std::ofstream::app);
    for(auto& inst: instances) {
        // if inst.instance_id in test_instances:
        if(inst.instance_id.find(algo_param.instance_id_prefix) != -1) {
            Heuristic heu(inst, algo_param);
            Bpp2dSol sol = heu.run();
            int n = int(index / 50);
            index += 1;
            impr_FA[n] += heu.impr_FA;
            impr_RD[n] += heu.impr_RD;
            impr_RC[n] += heu.impr_RC;
            impr_FB[n] += heu.impr_FB;
            total_ub += sol.obj();

            app<<inst.instance_id<<","
                <<std::to_string(inst.bin.width)<<","
                <<std::to_string(inst.bin.height)<<","
                <<std::to_string(inst.item_count)<<","
                <<algo_param.algorithm_id<<","
                <<std::to_string(algo_param.time_limit)<<","
                <<std::to_string(sol.obj())<<","
                <<std::to_string(timeGetTime() - heu.time_start)<<std::endl;
        }
    }
    app.close();
    outputArray("impr_FA= ", impr_FA);
    outputArray("impr_RD= ", impr_RD);
    outputArray("impr_RC= ", impr_RC);
    outputArray("impr_FB= ", impr_FB);
	std::cout<<algo_param.instance_id_prefix<<"  total_ub = "<<std::to_string(total_ub)<<std::endl;
	std::cout<<"lower_bound: "<<std::to_string(lower_bound)<<std::endl;
}

void outputArray(const char *s, std::vector<int> &array){
    std::cout<<s<<"[";
    for(const auto& i: array){
        std::cout<<i;
        if(&i != &array.back()){
            std::cout<<", ";
        }
    }
    std::cout<<"]"<<std::endl;
}

std::pair<int, std::vector<Bpp2d>> read_dataset(const std::vector<std::string> &paths){
    std::vector<Bpp2d> instances;
    int total_lowerBound = 0;
    for(auto &path: paths){
        std::ifstream fin(path);
        if (!fin.is_open()) {
            std::cerr << "File open failed! " << path << std::endl;
            std::exit(-1);
        }

        for(int i = 0; i<50; ++i) {
            Bpp2d inst;
            std::string buf;
            int class_id, item_count, relative_num;

            fin >> class_id >> buf >> buf;
            fin >> item_count >> buf >> buf >> buf;
            fin >> relative_num >> buf >> buf >> buf >> buf >> buf >> buf >> buf;

            inst.item_count = item_count;
            inst.instance_id = "class" + std::to_string(class_id) + "_" + std::to_string(item_count) + "_" + std::to_string(relative_num);

            Bin2d bin{};
            fin>>bin.height>>bin.width>>buf;
            bin.area = bin.width * bin.height;
            inst.bin = bin;

            int lower_bound = 0;
            int items_area = 0;
            double sum_by_same_width = 0, sum_by_same_height = 0;
            for(int j = 0; j < item_count; ++j){
                Item2d item{};
                fin>>item.height>>item.width;
                item.area = item.width * item.height;
                items_area += item.area;
                if(j == 0){
                    fin>>buf;
                }
                inst.items.push_back(item);

                if(item.width > 0.5 * bin.width && item.height > 0.5 * bin.height){
                    lower_bound += 1;
                }
                else if(item.width == 0.5 * bin.width && item.height > 0.5 * bin.height){
                    sum_by_same_width += 0.5;
                }
                else if(item.width > 0.5 * bin.width && item.height == 0.5 * bin.height){
                    sum_by_same_height += 0.5;
                }
            }

            lower_bound += static_cast<int>(ceil(sum_by_same_height)) + static_cast<int>(ceil(sum_by_same_width));
            lower_bound = std::max(static_cast<int>(std::ceil(1.0 * items_area/bin.area)), lower_bound);
            inst.lower_bound = lower_bound;
            total_lowerBound += lower_bound;

            instances.push_back(inst);
        }
        fin.close();
    }
    std::ifstream fin("D://Work//2DPacking//2D_Packing//problem//2dbpp//lowerbound.txt");
    total_lowerBound = 0;
    for(auto &instance: instances) {
        fin>>instance.lower_bound;
        total_lowerBound += instance.lower_bound;
    }
    std::pair<int, std::vector<Bpp2d>> ans(total_lowerBound, instances);
    return ans;
}

#endif //INC_2DPACKING_CPP_ALGO_HPP
