#include <limits.h>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// #include "AFSNode.hpp"
#include "BStarTree.hpp"
#include "Block.hpp"
#include "DataMgr.hpp"
#include "SymGroup.hpp"

struct AFSNode {
    // geometry after placement
    int x = 0, y = 0, w = 0, h = 0;

    // B*-tree links (must exist for later wiring)
    AFSNode* l_child = nullptr;
    AFSNode* r_child = nullptr;

    // symmetry info
    bool is_self = false;  // true → self-sym
    bool best_rotate = false;
    Block* rep_block;  // self-sym original
    Block* mate;       // second block of a pair (nullptr if self-sym)

    // convenience constructor
    AFSNode(Block* rep_block, int W, int H,
            bool is_self, Block* mate)
        : w(W), h(H), is_self(is_self), rep_block(rep_block), mate(mate) {}
};

class Slot {
   public:
    AFSNode* parent;
    AFSNode* itself;
    bool is_left;
    bool is_empty;
    Slot() = default;
    Slot(AFSNode* parent, AFSNode* itself, bool is_left, bool is_empty)
        : parent(parent), itself(itself), is_left(is_left), is_empty(is_empty) {
    }
};

class HierarchyNode {
   public:
    int x, y;
    int num_blocks;
    int w, h;
    int sym_line;  // x-axis
    AFSNode* root;
    vector<AFSNode*> pre_order;
    vector<AFSNode*> in_order;
    vector<AFSNode*> best_pre_order;
    vector<AFSNode*> best_in_order;
    AFSNode *chosen1, *chosen2;
    int prev_h_1, prev_h_2, prev_w_1, prev_w_2;
    Block *prev_blk_1, *prev_blk_2, *prev_mate_1, *prev_mate_2;
    vector<AFSNode*> node_list;
    SymGroup* sym_group;
    DataMgr* dataMgr;
    mt19937 rng;
    HierarchyNode(SymGroup* sym_group, int x, int y, DataMgr* dataMgr)
        : sym_group(sym_group), x(x), y(y), dataMgr(dataMgr) {
        num_blocks = sym_group->sym_pairs.size() +sym_group->self_sym_blocks.size();
        w = 0;
        h = 0;
        root = nullptr;
    }
    void HSolve();
    void initializeHNode();
    void perturbHNode();
    void calArea();
    void calCor();
    void SAHNode();
    void rotateBlock();
    void moveBlock();

    void buildPreOrder();
    void buildInOrder();
    AFSNode* rebuildRecur(int, int, int, int, unordered_map<AFSNode*, int>&);
    void rebuildTree();
    bool isDescendant(AFSNode* root, AFSNode* x) {
        if (!root) return false;
        if (root == x) return true;
        return isDescendant(root->l_child, x) || isDescendant(root->r_child, x);
    }
};