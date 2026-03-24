#pragma once
#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "DataMgr.hpp"
using namespace std;

class Writer {
    string output_path;
    ifstream output_file;
    DataMgr::ptr dataMgr;

   public:
    Writer(const string& output_path, DataMgr::ptr dataMgr)
        : output_path(output_path), dataMgr(move(dataMgr)) {}

    unique_ptr<DataMgr> write();
    int computeArea() {
        int max_x = 0, max_y = 0;
        for(auto& p : dataMgr->AllBlocks){
            Block* blk = p.second;
            if(blk->rotate){
                max_x = max(max_x, blk->x + blk->h);
                max_y = max(max_y, blk->y + blk->w);
            }
            else{
                max_x = max(max_x, blk->x + blk->w);
                max_y = max(max_y, blk->y + blk->h);
            }
        }
        return max_x * max_y;
    }
    inline void writeOutput();
};