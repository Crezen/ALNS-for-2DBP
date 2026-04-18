//
// Created by 寒蝉 on 2023-05-17.
//

#include "Bpp2dSol.h"

Bpp2dSol Bpp2dSol::clone(){
    Bpp2dSol sol(this->instance_id);
    for(auto &pack: this->packs){
        sol.packs.push_back(pack.clone());
    }
    return sol;
}

unsigned int Bpp2dSol::obj() const{
    return this->packs.size();
}

double Bpp2dSol::util(){
    int used = 0;
    for(auto &pack: this->packs){
        used += pack.used;
    }

    unsigned int n = this->packs.size();
    if(n > 1){
        n -= 1;
        used -= this->packs.back().used;
    }
    return 1.0 * used / (1.0 * n);
}

void Bpp2dSol::open_new_bin(const Bin2d &bin){
    Bin2dPack pack(bin);
    this->packs.emplace_back(pack);
}

void Bpp2dSol::sort(){
    auto compare = [](const Bin2dPack& p1, const Bin2dPack& p2) {
        return p1.used > p2.used;
    };
    std::sort(this->packs.begin(), this->packs.end(), compare);
    while(!this->packs.empty() && this->packs.back().placements.empty()) {
        this->packs.pop_back();
    }
}

std::string Bpp2dSol::to_json(){
    std::string ans = "{'instance_id': '" + this->instance_id + "', 'packs': [";
    int i = 0;
    for(auto &pack: this->packs){
        ans += pack.to_json();
        i += 1;
        if(i != this->obj()){
            ans += ", ";
        }
    }
    ans += "]}";
    return ans;
}
void Bpp2dSol::write_html(const std::string &path){
    // read text from head.html and tail.html
    std::string head = read_content(path + "head.html");
    std::string tail = read_content(path + "tail.html");

    // write text to ans.html
    std::string out_path = path + "alns\\" + this->instance_id + ".html";
    std::ofstream out(out_path);

    std::string json = this->to_json();
    out<<head<<"\r\n\t var json="<<json<<"; \r\n "<<tail;
    out.close();
}

std::string Bpp2dSol::read_content(const std::string &filename){
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cerr << "File open failed! " << filename << std::endl;
        std::exit(-1);
    }
    std::string content((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    fin.close();

    return content;
}