//
// Created by 寒蝉 on 2023-05-13.
//
#include "skyline.h"

Skyline::Skyline(const Bin2d &bin){
    this->segments.reserve(50);
    Segment segment = {0, (int)(bin.width - 1), (int)(bin.height)};
    segments.emplace_back(segment);
}

Skyline Skyline::clone(){
    Skyline skyline;
    for (const auto& element : this->segments) {
        Segment segment = {element.x1, element.x2, element.depth};
        skyline.segments.emplace_back(segment);
    }
    return skyline;
}

int Skyline::lowest_segment(){
    assert(!this->segments.empty());
    auto compare = [](const Segment& p1, const Segment& p2) {
        return p1.depth > p2.depth;
    };
    auto it = std::min_element(this->segments.begin(), this->segments.end(), compare);
    int minIndex = std::distance(this->segments.begin(), it);
    return minIndex;
}

int Skyline::h1(int segID){
    assert(segID < this->segments.size());
    if(segID == 0){
        return this->segments[segID].depth;
    }
    assert(this->segments[segID].depth > this->segments[segID - 1].depth);
    return this->segments[segID].depth - this->segments[segID - 1].depth;
}

int Skyline::h2(int segID){
    assert(segID < this->segments.size());
    if(segID == this->segments.size() - 1){
        return this->segments[segID].depth;
    }
    assert(this->segments[segID].depth > this->segments[segID + 1].depth);
    return this->segments[segID].depth - this->segments[segID + 1].depth;
}


void Skyline::remove_wasted(int segID){
    assert(segID < this->segments.size());
    this->segments[segID].depth -= std::min(h1(segID), h2(segID));
    attempt_merge(segID);
}

void Skyline::pack(bool if_right, int segID, int w, int h){

    assert(segID < this->segments.size());
    auto &it = this->segments[segID];
    assert(it.x2 - it.x1 + 1 >= w && h <= it.depth);

    if(it.x2 - it.x1 + 1 == w){
        it.depth -= h;
        attempt_merge(segID);
    }

    else {
        if(if_right){
            Segment tmp = {it.x2 - w + 1, it.x2, it.depth - h};
            it.x2 -= w;
            this->segments.insert(this->segments.begin() + segID + 1, tmp);
//            assert(this->segments[segID + 1].x1 == tmp.x1);
            attempt_merge(segID + 1);
        }
        else {
            Segment tmp = {it.x1, it.x1 + w - 1, it.depth - h};
            it.x1 += w;
            this->segments.insert(this->segments.begin() + segID, tmp);
//            assert(this->segments[segID].x2 == tmp.x1);
            attempt_merge(segID);
        }
    }
}

void Skyline::attempt_merge(int segID){
    if(segID != this->segments.size() - 1 && this->segments[segID].depth == this->segments[segID + 1].depth){
        this->segments[segID].x2 = this->segments[segID + 1].x2;
        this->segments.erase(this->segments.begin() + segID + 1);
    }
    if(segID != 0 && this->segments[segID].depth == this->segments[segID - 1].depth){
        this->segments[segID].x1 = this->segments[segID - 1].x1;
        this->segments.erase(this->segments.begin() + segID - 1);
    }
}

bool Skyline::is_empty(){
    return this->segments.size() == 1 && this->segments[0].depth == 0;
}

std::string Skyline::segment2json(const Segment &segment) {
    std::string ans = "[" + std::to_string(segment.x1) + ", "
                        + std::to_string(segment.x2) + ", "
                        + std::to_string(segment.depth) + "]";
    return ans;
}
std::string Skyline::to_json() {
    std::string ans = "{'segments': [";
    for(auto &segment: this->segments){
        ans += segment2json(segment);
        if(segment.x2 != this->segments.back().x2){
            ans += ", ";
        }
    }
    ans += "]}";
    return ans;
}