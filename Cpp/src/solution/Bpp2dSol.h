//
// Created by 寒蝉 on 2023-05-16.
//

#ifndef INC_2DPACKING_CPP_BPP2DSOL_H
#define INC_2DPACKING_CPP_BPP2DSOL_H

#include "Bin2dPack.h"
#include <algorithm>
#include <fstream>

class Bpp2dSol{
public:
    std::string instance_id;
    std::vector<Bin2dPack> packs;
public:
    Bpp2dSol() = default;;
    explicit Bpp2dSol(const std::string &instance_id) {
        this->instance_id = instance_id;
    }
    ~Bpp2dSol() = default;;

    Bpp2dSol clone();

    unsigned int obj() const;
    double util();
    void open_new_bin(const Bin2d &bin);
    void sort();

    std::string to_json();
    static std::string read_content(const std::string &path);
    void write_html(const std::string &path);

};
#endif //INC_2DPACKING_CPP_BPP2DSOL_H
