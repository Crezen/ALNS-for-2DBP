//
// Created by 寒蝉 on 2023-05-17.
//

#ifndef INC_2DPACKING_CPP_HEURISTIC_HPP
#define INC_2DPACKING_CPP_HEURISTIC_HPP

#include <windows.h>
#pragma comment(lib, "winmm.lib")

#include "../solution/Bpp2dSol.h"

class Heuristic{
public:
    std::string result_path;
    int random_seed;
    int time_limit;
    int iterLimitLocalSearch;
    int iterLimitUCT;

    double time_start;
    Bpp2d inst;
    std::vector<Item2d> items;

    int iter_FA;
    int iter_RD;
    int iter_RC;
    int iter_FB;

    int impr_FA;
    int impr_RD;
    int impr_RC;
    int impr_FB;

    int total_iter;
public:
    Heuristic() = default;;
    Heuristic(const Bpp2d &inst, const AlgoParam &param);
    ~Heuristic() = default;;

    Bpp2dSol run();
    void pre_locate(Bpp2dSol &sol);
    void construct(Bpp2dSol &sol);
    void area_first(Bpp2dSol &sol);
    void random_choose(Bpp2dSol &sol);
    void bin_first(Bpp2dSol &sol);
    void random_dropout(Bpp2dSol &sol);
    void callback(Bpp2dSol &sol);

    Bpp2dSol local_search(Bpp2dSol &sol);
    Bpp2dSol UCT(Bpp2dSol &sol);
};
#endif //INC_2DPACKING_CPP_HEURISTIC_HPP
