#pragma once
#include <memory>
#include <vector>
#include <unordered_map>

#include "Block.hpp"
#include "SymGroup.hpp"
using namespace std;

class DataMgr {
   public:
    using ptr = std::unique_ptr<DataMgr>;

    size_t cheat;
    unordered_map<string, Block*> AllBlocks;
    vector<SymGroup*> AllSymGroups;
    DataMgr() = default;
};