//
// Created by 寒蝉 on 2023-05-13.
//
#include "Bin2dPack.h"

Bin2dPack::Bin2dPack() {
    this->used = 0;
    this->waste = 0;
    this->pre_locate = false;
    this->placements.reserve(100);
}

Bin2dPack::Bin2dPack(const Bin2d &bin) {
    this->bin = bin;
    this->skyline = Skyline(bin);
    this->used = 0;
    this->waste = 0;
    this->pre_locate = false;
    this->placements.reserve(100);
}

Bin2dPack Bin2dPack::clone() {
    Bin2dPack pack;
    pack.bin = this->bin;
    pack.skyline = this->skyline.clone();
    pack.record_skylines = std::vector<recordSkyline>(this->record_skylines),
    pack.placements = std::vector<Placement>(this->placements);
    pack.used = this->used;
    pack.waste = this->waste;
    pack.pre_locate = this->pre_locate;

    return pack;
}

std::string Bin2dPack::to_json() {
    std::string ans;

    ans += "{'bin': {'width': " + std::to_string(this->bin.width)
            + ", 'height': " + std::to_string(this->bin.height)
            + ", 'area': " + std::to_string(this->bin.area) + "}, ";

    ans += "'skyline': " + this->skyline.to_json() + ", ";

    std::vector<std::string > placements_list;
    for(auto &placement: this->placements) {
        std::string s = "{'w': " + std::to_string(placement.item.width) +
                        ", 'h': " + std::to_string(placement.item.height) +
                        ", 'x1': " + std::to_string(placement.x1) +
                        ", 'y1': " + std::to_string(placement.y1) + "}";
        placements_list.emplace_back(s);
    }
//    while(!this->placements.empty()) {
//        auto &placement = this->placements.top();
//        std::string s = "{'w': " + std::to_string(placement.item.width) +
//                        ", 'h': " + std::to_string(placement.item.height) +
//                        ", 'x1': " + std::to_string(placement.x1) +
//                        ", 'y1': " + std::to_string(placement.y1) + "}";
//        placements_list.emplace_back(s);
//        this->placements.pop();
//    }

    ans += "'placements': [";
    for(int i = 0; i < placements_list.size(); i ++) {
        ans += placements_list[i];
        if(i != placements_list.size() - 1){
            ans += ", ";
        }
    }
    ans += "], ";

    ans += "'used': " + std::to_string(this->used)
            + ", 'waste': " + std::to_string(this->waste) + "}";

    return ans;
}

void Bin2dPack::place_item(bool if_right, int segID, const Item2d &item){
    int x1 = if_right ? this->skyline.segments[segID].x2 - item.width + 1 : this->skyline.segments[segID].x1;
    Placement p = {item, x1, this->bin.height - this->skyline.segments[segID].depth};
    this->skyline.pack(if_right, segID, item.width, item.height);
    this->placements.emplace_back(p);
    this->used += item.area;
}