//
// Created by 寒蝉 on 2023-05-12.
//

#ifndef INC_2DPACKING_CPP_SKYLINE_H
#define INC_2DPACKING_CPP_SKYLINE_H

#include <cassert>
#include <algorithm>
#include "struct.h"

class Skyline{
public:
    std::vector<Segment> segments;
public:
    Skyline(){
        this->segments.reserve(50);
    };
    ~Skyline() = default;;
    explicit Skyline(const Bin2d &bin);
    Skyline clone();

    int lowest_segment();
    int h1(int segID);
    int h2(int segID);
    void remove_wasted(int segID);
    void pack(bool if_right, int segID, int w, int h);
    void attempt_merge(int segID);

    bool is_empty();

    static std::string segment2json(const Segment &segment);
    std::string to_json();
};

#endif //INC_2DPACKING_CPP_SKYLINE_H
