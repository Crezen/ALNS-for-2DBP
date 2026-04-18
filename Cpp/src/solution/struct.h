//
// Created by 寒蝉 on 2023-05-13.
//

#ifndef INC_2DPACKING_CPP_STRUCT_H
#define INC_2DPACKING_CPP_STRUCT_H

#include <list>
#include "..\base\param.h"

struct Bin2d{
    int width;
    int height;
    int area;
};

struct Item2d{
    int width;
    int height;
    int area;
};

struct Bpp2d{
    int item_count;
    int lower_bound;
    Bin2d bin;
    std::string instance_id;
    std::vector<Item2d> items;
};

struct Placement{
    Item2d item;
    int x1;
    int y1;
};

struct Segment{
    int x1;
    int x2;
    int depth;
};

struct Packing{
    bool if_right;
    double fitness;
    int segID;
    int bin_id; // which pack
    int item_id;
};

#endif //INC_2DPACKING_CPP_STRUCT_H
