#pragma once
#include <algorithm>
#include <memory>
#include <omp.h>
#include <stack>
#include <cmath>
#include <random>
#include <chrono>

#include "DataMgr.hpp"
#include "SymGroup.hpp"
#include "Block.hpp"
#include "HierarchyNode.hpp"
#include "BStarTree.hpp"
// #include "AFSNode.hpp"
using namespace std;

struct OuterNode
{
    int x = 0, y = 0, w = 0, h = 0;
    bool placed = false; // true if placed

    OuterNode *l_child = nullptr;
    OuterNode *r_child = nullptr;

    bool is_macro = false; // true → self-sym
    Block *real_blk;
    string macro_name;

    OuterNode(int w, int h, bool is_macro, Block *real_blk)
        : w(w), h(h), is_macro(is_macro), real_blk(real_blk)
    {
        placed = false;
    }
};

class Espacio {
    public:
    OuterNode* parent;
    OuterNode* itself;
     bool is_left;
     bool is_empty;
     Espacio() = default;
     Espacio(OuterNode* parent, OuterNode* itself, bool is_left, bool is_empty)
         : parent(parent), itself(itself), is_left(is_left), is_empty(is_empty) {
     }
 };

struct Macro
{
    std::string name;
    int x, y;                             // lower-left corner of macro itself
    int w, h;                             // macro size
    int goalY;                            // max height allowed for rows on this macro
    Block *firstRow = nullptr;            // anchor of row-0 (will be wired)
    OuterNode *real_outer_node = nullptr; // real outer node (for wiring)
};

class Floorplan
{
public:
    int tmp = 0;

    clock_t start_time;
    double duration;
    mt19937 rng;
    DataMgr::ptr dataMgr;
    int w, h; // width and height of the whole floorplan

    // for building tree
    OuterNode *root; // root of the outer tree(macro)
    OuterNode *nor_root;
    vector<OuterNode *> outer_nodes;
    vector<OuterNode *> outer_tree;
    vector<OuterNode *> pre_order;
    vector<OuterNode *> in_order;
    vector<OuterNode *> best_pre_order;
    vector<OuterNode *> best_in_order;

    OuterNode *chosen1, *chosen2;
    int prev_h_1, prev_h_2, prev_w_1, prev_w_2;
    Block *prev_blk_1, *prev_blk_2;
    

    // int cur_wall;

    Floorplan(DataMgr::ptr dataMgr) : dataMgr(move(dataMgr)){}

    unique_ptr<DataMgr> solve();
    void setSeed();

    // for building tree
    void treeSolve(vector<HierarchyNode *> &);
    void placeOnMacro(int);
    void createNodes();
    void initializeTree(vector<HierarchyNode *> &);
    void buildPreOrder();
    void buildInOrder();
    void buildTree();
    int calArea();
    void public2Solver();
    void public3Solver();

    void perturb();
    void SA();
    void SA2();
    void rotateBlock();
    void moveBlock();
    void swapBlock();
    OuterNode *rebuildRecur(int, int, int, int, unordered_map<OuterNode *, int> &);
    void rebuildTree();
    bool isDescendant(OuterNode* root, OuterNode* x) {
        if (!root) return false;
        if (root == x) return true;
        return isDescendant(root->l_child, x) || isDescendant(root->r_child, x);
    }
};