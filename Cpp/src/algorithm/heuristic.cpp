//
// Created by 寒蝉 on 2023-05-17.
//
#include "heuristic.h"

Heuristic::Heuristic(const Bpp2d &inst, const AlgoParam &param){

    this->result_path = param.path_result + "\\";
    this->random_seed = param.random_seed;
    this->time_limit = param.time_limit;
    this->iterLimitLocalSearch = param.iter_limit_localSearch;
    this->iterLimitUCT = param.iter_limit_UCT;

    this->time_start = 0.0;
    this->inst = inst;
    this->items = inst.items;

    this->iter_FA = 0;
    this->iter_RD = 0;
    this->iter_RC = 0;
    this->iter_FB = 0;

    this->impr_FA = 0;
    this->impr_RD = 0;
    this->impr_RC = 0;
    this->impr_FB = 0;

    this->total_iter = 0;
}

Bpp2dSol Heuristic::run(){
    this->time_start = timeGetTime();
    srand(this->random_seed);

    std::cout<<"\n"<<this->inst.instance_id<<"\tlower_bound->\t"<<std::to_string(this->inst.lower_bound)<<" :"<<std::endl;

    // run heuristic
    Bpp2dSol sol(this->inst.instance_id);
    this->pre_locate(sol);
    this->construct(sol);
    std::cout<<"\tconstruct->\tobj->\t"<<std::to_string(sol.obj())<<"\ttime->\t"<<std::to_string((timeGetTime() - this->time_start) / 1000.0)<<"s"<<std::endl;
    sol = this->local_search(sol);
//    sol = this->UCT(sol)

    // output
    std::cout<<"\tfinal_obj->\t"<<std::to_string(sol.obj())<<"\ttime->\t"<<std::to_string((timeGetTime() - this->time_start) / 1000.0)<<"s"<<std::endl;
    sol.write_html(this->result_path);

    std::cout<<"impr_FA->\t"<<std::to_string(this->impr_FA)
            <<"\timpr_RC->\t"<<std::to_string(this->impr_RC)
            <<"\timpr_FB->\t"<<std::to_string(this->impr_FB)
            <<"\timpr_RD->\t"<<std::to_string(this->impr_RD)<<std::endl;

    std::cout<<"iter_FA->\t"<<std::to_string(this->iter_FA)
            <<"\titer_RC->\t"<<std::to_string(this->iter_RC)
            <<"\titer_FB->\t"<<std::to_string(this->iter_FB)
            <<"\titer_RD->\t"<<std::to_string(this->iter_RD)<<std::endl;

    return sol;
}

void Heuristic::pre_locate(Bpp2dSol &sol){
    int width = this->inst.bin.width;
    int height = this->inst.bin.height;

    for(int i = 0; i < this->items.size(); ++i) {
        if (this->items[i].width > 0.5 * width && this->items[i].height > 0.5 * height) {
            sol.open_new_bin(this->inst.bin);
            sol.packs.back().pre_locate = true;
            auto it = sol.packs.back().skyline.segments.begin();
            sol.packs.back().place_item(false, 0, this->items[i]);
            sol.packs.back().record_skylines.emplace_back(recordSkyline{
                    sol.packs.back().skyline.clone(),
                    sol.packs.back().placements.size()-1,
                    sol.packs.back().used,
                    sol.packs.back().waste});
            this->items.erase(this->items.begin() + i);
            --i;
        }
    }
    if(!sol.packs.empty()) {
        sol.sort();
    }
}

void Heuristic::construct(Bpp2dSol &sol){
    std::vector<Packing> best_fits;
    bool b1, b2, b3;
    double fitness;
    int item_width, item_height;
    while(!this->items.empty()) {
        // if the last pack is not empty, then open new pack
        if (sol.packs.empty() || sol.packs.back().used != 0) {
            sol.open_new_bin(this->inst.bin);
        }

        int available = 0;
        // for every pack, find their best fit
        for (int bin_id = 0; bin_id < sol.packs.size(); ++bin_id) {
            auto &pack = sol.packs[bin_id];
            available += pack.bin.area - pack.used - pack.waste;

            // if fitness == -1, that mean best_fit not found
            Packing best_fit = {.fitness = -1};

            // find the best_fit of the lowest segment
            // if there's no available fit of this segment, then remove waste and search the next segment
            while (best_fit.fitness == -1 && !pack.skyline.is_empty()) {
                int segID = pack.skyline.lowest_segment();
                auto &segment = pack.skyline.segments[segID];
                int depth = segment.depth;
                int h1 = pack.skyline.h1(segID);
                int h2 = pack.skyline.h2(segID);
                int width = segment.x2 - segment.x1 + 1;

                // for this segment, search evert item to find the best fit
                for (int i = 0; i < this->items.size(); ++i) {
                    // check if this item can be packed in this segment

                    item_width = this->items[i].width, item_height = this->items[i].height;
                    if (item_width <= width && item_height <= depth) {
                        b1 = item_width == width;
                        b2 = item_height == h1;
                        b3 = item_height == h2;
                        fitness = b1 + (b2 || b3) + (b1 && b2 && b3) + 1.0 * this->items[i].area / available / (bin_id + 1);

                        // if this fit is better, record it
                        if (fitness > best_fit.fitness) {
                            best_fit = {.fitness = fitness, .segID = segID,  .bin_id = bin_id, .item_id = i};
                            if (b3 || (! b2 && h2 > h1)) {
                                best_fit.if_right = true;
                            } else {
                                best_fit.if_right = false;
                            }
                        }
                    }
                }
                if (best_fit.fitness == -1 && !pack.placements.empty()) {
                    pack.record_skylines.emplace_back(recordSkyline{pack.skyline.clone(), pack.placements.size() - 1, pack.used, pack.waste});
                    pack.waste += min(h1, h2) * width;
                    pack.skyline.remove_wasted(segID);

                }
            }
            if (best_fit.fitness != -1) {
                best_fits.emplace_back(best_fit);
            }
        }
        assert(!best_fits.empty());
        auto compare = [](const Packing &p1, const Packing &p2) {
            return p1.fitness < p2.fitness;
        };
        auto best_fit = *std::max_element(best_fits.begin(), best_fits.end(), compare);
        sol.packs[best_fit.bin_id].place_item(
                best_fit.if_right,
                best_fit.segID,
                this->items[best_fit.item_id]
        );
        best_fits.clear();

        // remove invalid item
        this->items.erase(this->items.begin() + best_fit.item_id);
        sol.sort();

    }
}

void Heuristic::area_first(Bpp2dSol &sol){
    std::vector<Packing> best_fits;
    bool b1, b2, b3;
    double fitness;
    int item_width, item_height;
    while(!this->items.empty()) {
        // if the last pack is not empty, then open new pack
        if (sol.packs.empty() || sol.packs.back().used != 0) {
            sol.open_new_bin(this->inst.bin);
        }

        int available = 0;
        // for every pack, find their best fit
        for (int bin_id = 0; bin_id < sol.packs.size(); ++bin_id) {
            auto &pack = sol.packs[bin_id];
            available += pack.bin.area - pack.used - pack.waste;

            // if fitness == -1, that mean best_fit not found
            Packing best_fit = {.fitness = -1};

            // find the best_fit of the lowest segment
            // if there's no available fit of this segment, then remove waste and search the next segment
            while (best_fit.fitness == -1 && !pack.skyline.is_empty()) {
                int segID = pack.skyline.lowest_segment();
                auto &segment = pack.skyline.segments[segID];
                int depth = segment.depth;
                int h1 = pack.skyline.h1(segID);
                int h2 = pack.skyline.h2(segID);
                int width = segment.x2 - segment.x1 + 1;

                // for this segment, search evert item to find the best fit
                for (int i = 0; i < this->items.size(); ++i) {
                    // check if this item can be packed in this segment
                    item_width = this->items[i].width, item_height = this->items[i].height;
                    if (item_width <= width && item_height <= depth) {
                        b1 = item_width == width;
                        b2 = item_height == h1;
                        b3 = item_height == h2;
                        fitness = b1 + (b2 || b3) + (b1 && b2 && b3) + 1.0 * this->items[i].area / available;

                        // if this fit is better, record it
                        if (fitness > best_fit.fitness) {
                            best_fit = {.fitness = fitness, .segID = segID,  .bin_id = bin_id, .item_id = i};
                            if (b3 || (! b2 && h2 > h1)) {
                                best_fit.if_right = true;
                            } else {
                                best_fit.if_right = false;
                            }
                        }
                    }
                }
                if (best_fit.fitness == -1 && !pack.placements.empty()) {
                    pack.record_skylines.emplace_back(recordSkyline{pack.skyline.clone(), pack.placements.size() - 1, pack.used, pack.waste});
                    pack.waste += min(h1, h2) * width;
                    pack.skyline.remove_wasted(segID);

                }
            }
            if (best_fit.fitness != -1) {
                best_fits.emplace_back(best_fit);
            }
        }
        assert(!best_fits.empty());
        auto compare = [](const Packing &p1, const Packing &p2) {
            return p1.fitness < p2.fitness;
        };
        auto best_fit = *std::max_element(best_fits.begin(), best_fits.end(), compare);
        sol.packs[best_fit.bin_id].place_item(
                best_fit.if_right,
                best_fit.segID,
                this->items[best_fit.item_id]
        );
        best_fits.clear();

        // remove invalid item
        this->items.erase(this->items.begin() + best_fit.item_id);
        sol.sort();

    }
}

void Heuristic::random_choose(Bpp2dSol &sol){
    std::vector<Packing> best_fits;
    bool b1, b2, b3;
    double fitness;
    int item_width, item_height, gap_h1, gap_h2;
    while(!this->items.empty()) {
        // if the last pack is not empty, then open new pack
        if (sol.packs.empty() || sol.packs.back().used != 0) {
            sol.open_new_bin(this->inst.bin);
        }

        int available = 0;
        // for every pack, find their best fit
        for (int bin_id = 0; bin_id < sol.packs.size(); ++bin_id) {
            auto &pack = sol.packs[bin_id];
            available += pack.bin.area - pack.used - pack.waste;

            // if fitness == -1, that mean best_fit not found
            Packing best_fit = {.fitness = -1};

            // find the best_fit of the lowest segment
            // if there's no available fit of this segment, then remove waste and search the next segment
            while (best_fit.fitness == -1 && !pack.skyline.is_empty()) {
                int segID = pack.skyline.lowest_segment();
                auto &segment = pack.skyline.segments[segID];
                int depth = segment.depth;
                int h1 = pack.skyline.h1(segID);
                int h2 = pack.skyline.h2(segID);
                int width = segment.x2 - segment.x1 + 1;

                // for this segment, search evert item to find the best fit
                for (int i = 0; i < this->items.size(); ++i) {
                    // check if this item can be packed in this segment
                    item_width = this->items[i].width, item_height = this->items[i].height;
                    if (item_width <= width && item_height <= depth) {
                        gap_h1 = abs(h1 - item_height);
                        gap_h2 = abs(h2 - item_height);
                        fitness = 1.0 / (min(gap_h1, gap_h2) + 1) + 1.0 / abs(width - item_width + 1);

                        // if this fit is better, record it
                        if (fitness > best_fit.fitness) {
                            best_fit = {.fitness = fitness, .segID = segID,  .bin_id = bin_id, .item_id = i};
                            if (item_height == h2 || (item_height != h1 && h2 > h1)) {
                                best_fit.if_right = true;
                            } else {
                                best_fit.if_right = false;
                            }
                        }
                    }
                }
                if (best_fit.fitness == -1 && !pack.placements.empty()) {
                    pack.record_skylines.emplace_back(recordSkyline{pack.skyline.clone(), pack.placements.size() - 1, pack.used, pack.waste});
                    pack.waste += min(h1, h2) * width;
                    pack.skyline.remove_wasted(segID);

                }
            }
            if (best_fit.fitness != -1) {
                best_fits.emplace_back(best_fit);
            }
        }
        assert(!best_fits.empty());
        auto best_fit = best_fits[rand() % best_fits.size()];
        sol.packs[best_fit.bin_id].place_item(
                best_fit.if_right,
                best_fit.segID,
                this->items[best_fit.item_id]
        );
        best_fits.clear();

        // remove invalid item
        this->items.erase(this->items.begin() + best_fit.item_id);
        sol.sort();

    }
}

void Heuristic::bin_first(Bpp2dSol &sol){
    std::vector<Packing> best_fits;
    bool b1, b2, b3;
    double fitness;
    int item_width, item_height;
    while(!this->items.empty()) {
        // if the last pack is not empty, then open new pack
        if (sol.packs.empty() || sol.packs.back().used != 0) {
            sol.open_new_bin(this->inst.bin);
        }

        int available = 0;
        // for every pack, find their best fit
        for (int bin_id = 0; bin_id < sol.packs.size(); ++bin_id) {
            auto &pack = sol.packs[bin_id];
            available += pack.bin.area - pack.used - pack.waste;

            // if fitness == -1, that mean best_fit not found
            Packing best_fit = {.fitness = -1};

            // find the best_fit of the lowest segment
            // if there's no available fit of this segment, then remove waste and search the next segment
            while (best_fit.fitness == -1 && !pack.skyline.is_empty()) {
                int segID = pack.skyline.lowest_segment();
                auto &segment = pack.skyline.segments[segID];
                int depth = segment.depth;
                int h1 = pack.skyline.h1(segID);
                int h2 = pack.skyline.h2(segID);
                int width = segment.x2 - segment.x1 + 1;

                // for this segment, search evert item to find the best fit
                for (int i = 0; i < this->items.size(); ++i) {
                    // check if this item can be packed in this segment

                    item_width = this->items[i].width, item_height = this->items[i].height;
                    if (item_width <= width && item_height <= depth) {
                        b1 = item_width == width;
                        b2 = item_height == h1;
                        b3 = item_height == h2;
                        fitness = b1 + (b2 || b3) + (b1 && b2 && b3) + 1.0 / (bin_id + 1);

                        // if this fit is better, record it
                        if (fitness > best_fit.fitness) {
                            best_fit = {.fitness = fitness, .segID = segID,  .bin_id = bin_id, .item_id = i};
                            if (b3 || (! b2 && h2 > h1)) {
                                best_fit.if_right = true;
                            } else {
                                best_fit.if_right = false;
                            }
                        }
                    }
                }
                if (best_fit.fitness == -1 && !pack.placements.empty()) {
                    pack.record_skylines.emplace_back(recordSkyline{pack.skyline.clone(), pack.placements.size() - 1, pack.used, pack.waste});
                    pack.waste += min(h1, h2) * width;
                    pack.skyline.remove_wasted(segID);

                }
            }
            if (best_fit.fitness != -1) {
                best_fits.emplace_back(best_fit);
            }
        }
        assert(!best_fits.empty());
        auto compare = [](const Packing &p1, const Packing &p2) {
            return p1.fitness < p2.fitness;
        };
        auto best_fit = *std::max_element(best_fits.begin(), best_fits.end(), compare);
        sol.packs[best_fit.bin_id].place_item(
                best_fit.if_right,
                best_fit.segID,
                this->items[best_fit.item_id]
        );
        best_fits.clear();

        // remove invalid item
        this->items.erase(this->items.begin() + best_fit.item_id);
        sol.sort();

    }
}

void Heuristic::random_dropout(Bpp2dSol &sol){
    }

void Heuristic::callback(Bpp2dSol &sol){
    if(sol.packs.size()>1) {
        double avg_util = sol.util();

        for(int i = 0; i < sol.packs.size(); ++i){
            if (sol.packs[i].pre_locate){
                continue;
            }
            double p = static_cast<double>(rand()) / RAND_MAX;
            double util = 1.0 * sol.packs[i].used / sol.packs[i].bin.area;
            if ((i == sol.packs.size() - 1) || (p < 1 - util) || (util < avg_util && p < 0.3) || (util > avg_util && p < 0.1)) {
//                while(!sol.packs[i].placements.empty()){
//                    this->items.emplace_back(sol.packs[i].placements.top().item);
//                    sol.packs[i].placements.pop();
//                }
                for(auto &placement: sol.packs[i].placements){
                    this->items.emplace_back(placement.item);
                }
                sol.packs.erase(sol.packs.begin() + i);
                --i;
            }
        }
    }

    // randomly back to the skyline based on their utilization
    if (!sol.packs.empty()) {
        for (auto& pack : sol.packs) {
            if (pack.record_skylines.empty()) {
                continue;
            }

            double rate_sum = 0.0;
            for (const auto& record_skyline : pack.record_skylines) {
                double rate = 1.0 * record_skyline.used / (record_skyline.used + record_skyline.waste) - 0.3;
                rate_sum += rate;
            }

            for (int i = 0; i < pack.record_skylines.size(); ++i) {
                auto &record_skyline = pack.record_skylines[i];
                double p = static_cast<double>(rand()) / RAND_MAX;
                double rate = 1.0 * record_skyline.used / (record_skyline.used + record_skyline.waste) - 0.3;

                if (p < rate / rate_sum) {
                    auto &[skyline, index, used, waste] = record_skyline;
                    pack.skyline = skyline;
                    pack.record_skylines.erase(pack.record_skylines.begin() + i, pack.record_skylines.end());
                    pack.used = used;
                    pack.waste = waste;

//                    int n = pack.placements.size() - 1 - index;
//                    while(n != 0){
//                        items.emplace_back(pack.placements.top().item);
//                        pack.placements.pop();
//                    }
                    for(int j = index + 1; j < pack.placements.size(); ++j) {
                        items.emplace_back(pack.placements[j].item);
                    }

                    pack.placements.erase(pack.placements.begin() + index + 1, pack.placements.end());
                    break;
                }
            }
        }
    }
    if(!sol.packs.empty()) {
        sol.sort();
    }
}

Bpp2dSol Heuristic::local_search(Bpp2dSol &sol){
    Bpp2dSol best_sol = sol.clone();
    int non_improve = 0;

    while(non_improve < this->iterLimitLocalSearch && (timeGetTime() - this->time_start) / 1000.0 < this->time_limit) {
        if (best_sol.obj() == this->inst.lower_bound) {
            break;
        }

        Bpp2dSol sol1 = sol.clone();
        Bpp2dSol sol2 = sol.clone();
//        Bpp2dSol sol1 = sol.clone();
        this->callback(sol);
        this->area_first(sol);

//        Bpp2dSol sol2 = sol.clone();
        this->callback(sol1);
        this->bin_first(sol1);

        this->callback(sol2);
        this->random_choose(sol2);

        this->iter_FA ++, this->iter_FB ++, this->iter_RC ++;
        if(sol1.util() > sol.util() && sol1.util() > sol2.util()) {
            sol = sol1;
            this->impr_FB++;
        } else if(sol2.util() > sol.util() && sol2.util() > sol1.util()) {
            sol = sol2;
            this->impr_RC++;
        }

        if (sol.util() > best_sol.util()) {
            std::cout << "\titerator-> " << std::to_string(this->total_iter) << "\tobj->\t" << std::to_string(sol.obj())
                      << "\tutil->\t" << std::to_string(sol.util())
                      << "%\ttime->\t" << std::to_string((timeGetTime() - this->time_start) / 1000) << "s" << std::endl;
            best_sol = sol.clone();
            non_improve = 0;
        } else {
            non_improve += 1;
            this->total_iter += 1;
        }
    }

    return best_sol;
}

Bpp2dSol Heuristic::UCT(Bpp2dSol &sol){
    return sol;
}