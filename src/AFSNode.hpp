#include <iostream>
#include <string>
#include <vector>

#include "Block.hpp"
#include "DataMgr.hpp"

class AFSNode {
   public:
    Block* rep_block;
    int w, h, x, y;
    AFSNode *l_child, *r_child;
    bool is_self;
    Block* sym_block;
    AFSNode() = default;
    AFSNode(Block* rep_block, int w, int h, bool is_self, Block* sym_block)
        : rep_block(rep_block), w(w), h(h), is_self(is_self), sym_block(sym_block) {
        l_child = nullptr;
        r_child = nullptr;
    }
};