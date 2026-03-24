#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Block {
   public:
    const int idx;
    const string name;
    int w;
    int h;
    int x;
    int y;
    bool rotate;
    bool is_sym;

    Block() = default;
    Block(const int idx, int w, int h, string name)
        : idx(idx), w(w), h(h), name(name) {
        is_sym = false;
    }
    void assign(int new_x, int new_y, bool new_rotate){
        x = new_x;
        y = new_y;
        rotate = new_rotate;
    }
};

class SymPair {
   public:
    Block* blk1;
    Block* blk2;

    SymPair() = default;
    SymPair(Block* blk1, Block* blk2) : blk1(blk1), blk2(blk2) {}
};
