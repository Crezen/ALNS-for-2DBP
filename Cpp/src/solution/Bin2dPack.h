//
// Created by 寒蝉 on 2023-05-13.
//

#ifndef INC_2DPACKING_CPP_BIN2DPACK_H
#define INC_2DPACKING_CPP_BIN2DPACK_H

#include "skyline.h"
#include <stack>

struct recordSkyline{
    Skyline skyline;
    unsigned int index;
    int used;
    int waste;
};
class Bin2dPack{
public:
    Bin2d bin{};
    Skyline skyline;
    std::vector<recordSkyline> record_skylines;
    std::vector<Placement> placements;
    int used;
    int waste;
    bool pre_locate;
public:
    Bin2dPack();
    explicit Bin2dPack(const Bin2d &bin);
    ~Bin2dPack() = default;;
    Bin2dPack clone();

    std::string to_json();
    void place_item(bool if_right, int segID, const Item2d &item);
};

#endif //INC_2DPACKING_CPP_BIN2DPACK_H
