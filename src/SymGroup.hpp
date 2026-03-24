#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Block.hpp"
#include "DataMgr.hpp"

using namespace std;

class SymGroup {
   public:
    const int idx;
    vector<SymPair*> sym_pairs;
    vector<Block*> self_sym_blocks;
    bool rotate;

    SymGroup() = default;
    SymGroup(const int idx)
        : idx(idx){

    }
};
