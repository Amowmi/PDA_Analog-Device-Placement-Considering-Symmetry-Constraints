#include "HierarchyNode.hpp"

double deadRatio(double chip_area, double used_area) {
    return ((double)(chip_area - used_area) / (double)chip_area);
}

void HierarchyNode::HSolve() {
    int used_area = 0;
    for (auto& n : sym_group->self_sym_blocks) used_area += n->h * n->w;
    for (auto& n : sym_group->sym_pairs) used_area += n->blk1->w * n->blk1->h * 2;
    
    initializeHNode();
    buildInOrder();
    buildPreOrder();
    calArea();
    calCor();
    if (deadRatio(w * h, used_area) > 0.05) {
        SAHNode();
    }
    buildInOrder();
    buildPreOrder();
    calArea();
    calCor();

}

void HierarchyNode::initializeHNode() {
    vector<AFSNode*> sorted_pair_blocks;
    vector<AFSNode*> sorted_self_blocks;
    int max_y = 0;
    AFSNode* prev = nullptr;

    if (sym_group->self_sym_blocks.size() > 0) {
        for (auto& blk : sym_group->self_sym_blocks) {
            if (blk->w > blk->h) {
                AFSNode* new_afs_node = new AFSNode(blk, blk->h / 2, blk->w, true, nullptr);
                sorted_self_blocks.push_back(new_afs_node);
            } else {
                AFSNode* new_afs_node = new AFSNode(blk, blk->w / 2, blk->h, true, nullptr);
                sorted_self_blocks.push_back(new_afs_node);
            }
        }
        sort(sym_group->self_sym_blocks.begin(), sym_group->self_sym_blocks.end(), [](Block* a, Block* b) {
            return a->w > b->w;
        });

        for (auto& blk : sorted_self_blocks) {
            if (!prev) root = blk;
            if (prev) prev->r_child = blk;
            prev = blk;
            max_y += blk->h;
        }
    }
    for (auto& sym_pair : sym_group->sym_pairs) {
        max_y = max(max_y, max(sym_pair->blk1->h, sym_pair->blk1->w));
    }
    for (auto& sym_pair : sym_group->sym_pairs) {
        Block* blk = sym_pair->blk1;
        if (blk->w < blk->h) {
            blk->rotate = true;
            AFSNode* new_afs_node = new AFSNode(blk, blk->h, blk->w, false, sym_pair->blk2);
            sorted_pair_blocks.push_back(new_afs_node);
        } else {
            AFSNode* new_afs_node = new AFSNode(blk, blk->w, blk->h, false, sym_pair->blk2);
            sorted_pair_blocks.push_back(new_afs_node);
        }
    }
    sort(sym_group->self_sym_blocks.begin(), sym_group->self_sym_blocks.end(), [](Block* a, Block* b) {
        return a->w > b->w;
    });
    AFSNode* n = prev;  // n is the bottom of the current stack
    int cur_y = 0;
    for (int i = 0; i < sorted_pair_blocks.size(); ++i) {
        auto& block = sorted_pair_blocks[i];
        if (!prev) root = block;
        if (i == 0) {
            // the first block, l_child of the prev if it exist
            if (prev) {
                prev->l_child = block;
            }
            prev = block;
            n = block;
            cur_y = block->h;
        } else {
            if (cur_y + block->h <= max_y && max(block->h, block->w) != max_y) {
                // put on top
                prev->r_child = block;
                prev = block;
                cur_y += block->h;
            } else {
                // put on right
                n->l_child = block;
                n = block;
                prev = block;
                cur_y = block->h;
            }
        }
    }
}

void HierarchyNode::perturbHNode() {
    std::uniform_int_distribution<int> dist(0, 1);
    int perturb_type = dist(rng);
    switch (perturb_type) {
        case 0: {
            rotateBlock();
            break;
        }
        case 1: {
            moveBlock();
            break;
        }
    }
}
void HierarchyNode::calArea() {
    // ---- 1. Place the reps using the TA's BStarTree ----
    struct Wrap : Node<int> {
        AFSNode* ref;
        explicit Wrap(AFSNode* p) : ref(p) {
            width = p->w;
            height = p->h;
            lchild = rchild = nullptr;
        }
    };
    std::vector<Wrap*> wraps_pre, wrap_in;  // keep ownership here
    unordered_map<AFSNode*, Wrap*> map_mode_to_wrap;
    wraps_pre.reserve(pre_order.size());
    wrap_in.reserve(in_order.size());
    for (auto& node : pre_order) {
        map_mode_to_wrap[node] = new Wrap(node);
        wraps_pre.push_back(map_mode_to_wrap[node]);
    }
    for (AFSNode* n : in_order) {
        wrap_in.push_back(map_mode_to_wrap[n]);  // allocate once
    }

    std::vector<Node<int>*> preorder, inorder;
    preorder.reserve(wraps_pre.size());
    inorder.reserve(wrap_in.size());

    for (Wrap* w : wraps_pre) preorder.push_back(w);
    for (Wrap* w : wrap_in) inorder.push_back(w);  // same order or your own order

    BStarTree<int> bStarTree;
    bStarTree.buildTree(preorder, inorder);
    bStarTree.setPosition();
    pair<int, int> w_h = bStarTree.getArea();
    w = w_h.first;
    h = w_h.second;

    node_list.clear();
    for (Wrap* w : wrap_in) {
        w->ref->x = w->x;  // x, y calculated by setPosition()
        w->ref->y = w->y;
        node_list.push_back(w->ref);

        delete w;  // destroy wrapper
    }
}

void HierarchyNode::calCor() {
    int axis = w;
    for (auto& n : pre_order) {
        if (n && !n->is_self) {
            n->rep_block->x = x + axis + n->x;
            n->rep_block->y = y + n->y;

            n->mate->x = x + axis - n->w - n->x;
            n->mate->y = y + n->y;
            if (dataMgr->AllBlocks[n->rep_block->name]->w != n->w) {
                n->rep_block->rotate = true;
                n->mate->rotate = true;
            } else {
                n->rep_block->rotate = false;
                n->mate->rotate = false;
            }
            if(n->rep_block->w != n->mate->w) n->mate->rotate = !n->mate->rotate;
        } else if (n) {
            n->rep_block->x = x + axis - (n->w) - (n->x);
            n->rep_block->y = y + n->y;
            if (dataMgr->AllBlocks[n->rep_block->name]->w / 2 != n->w) {
                n->rep_block->rotate = true;
            } else
                n->rep_block->rotate = false;
        }
    }
}

void HierarchyNode::SAHNode() {
    int ouo = 0;
    // paras
    double T = 1000.0, T_MIN = 1.0;
    double R = 0.95;           // 降溫幅度
    int N = 100 * num_blocks;  // 一個溫度跑幾遍
    double REJ_R = 0.95;

    int num_uphill, num_moves, num_rej;

    int cost = w * h;
    int best_cost = w * h;
    best_in_order = in_order;
    best_pre_order = pre_order;

    vector<AFSNode*> prev_pre_order, prev_in_order;
    unordered_map<AFSNode*, pair<int, int>> prev_shape;
    unordered_map<AFSNode*, pair<int, int>> best_shape;
    for (auto& n : pre_order) {
        best_shape[n] = make_pair(n->w, n->h);
    }

    while (1) {
        num_uphill = num_moves = num_rej = 0;

        while (num_uphill <= N && num_moves <= 2 * N) {
            prev_pre_order = pre_order;
            prev_in_order = in_order;
            prev_shape.clear();
            for (auto& n : pre_order) {
                prev_shape[n] = make_pair(n->w, n->h);
            }
            perturbHNode();
            buildInOrder();
            buildPreOrder();
            rebuildTree();
            calArea();
            calCor();
            int new_cost = w * h;
            int delta = new_cost - cost;
            num_moves++;

            // Acceptance criterion
            if (delta <= 0 || ((double)rand() / RAND_MAX) < exp(-delta / T)) {
                cost = new_cost;

                if (delta > 0)
                    num_uphill++;

                if (cost < best_cost) {
                    best_cost = cost;
                    best_in_order = in_order;
                    best_pre_order = pre_order;
                    best_shape.clear();
                    for (auto& n : pre_order) {
                        best_shape[n] = make_pair(n->w, n->h);
                    }
                }

            } else {
                num_rej++;
                // have to roll back
                // 1. rotate back
                for (auto& n : pre_order) {
                    n->w = prev_shape[n].first;
                    n->h = prev_shape[n].second;
                }

                // 2. roll back in/pre order
                pre_order = prev_pre_order;
                in_order = prev_in_order;
                rebuildTree();
            }
        }

        T *= R;  // Reduce temperature
        if (T < T_MIN || num_rej > num_moves * REJ_R)
            break;
    }
    in_order = best_in_order;
    pre_order = best_pre_order;
    for (auto& n : pre_order) {
        n->w = best_shape[n].first;
        n->h = best_shape[n].second;
    }
    rebuildTree();
}

void HierarchyNode::rotateBlock() {
    vector<int> non_self_indices;
    for (int i = 0; i < pre_order.size(); ++i) {
        AFSNode* afs_node = pre_order[i];
        if (afs_node && !afs_node->is_self) {
            non_self_indices.push_back(i);
        }
    }
    if (non_self_indices.size() == 0) return;
    std::uniform_int_distribution<int> dist(0, non_self_indices.size() - 1);
    int idx = dist(rng);
    swap(pre_order[non_self_indices[idx]]->w, pre_order[non_self_indices[idx]]->h);
}

void HierarchyNode::moveBlock() {
    vector<Slot*> blocks;
    vector<Slot*> emptys;
    for (int i = 0; i < pre_order.size(); ++i) {
        auto& n = pre_order[i];
        if (n->l_child && !n->l_child->is_self) blocks.push_back(new Slot(n, n->l_child, true, false));
        if (n->r_child && !n->r_child->is_self) blocks.push_back(new Slot(n, n->r_child, false, false));
    }
    if (blocks.empty()) return;
    uniform_int_distribution<> dist1(0, blocks.size() - 1);
    int idx1 = dist1(rng);
    Slot* slot1 = blocks[idx1];

    for (int i = 0; i < pre_order.size(); ++i) {
        auto& n = pre_order[i];
        if (!n->l_child && !isDescendant(slot1->itself, n)) emptys.push_back(new Slot(n, nullptr, true, true));
        if (!n->r_child && !isDescendant(slot1->itself, n)) emptys.push_back(new Slot(n, nullptr, false, true));
    }
    if (emptys.empty()) return;
    uniform_int_distribution<> dist2(0, emptys.size() - 1);
    int idx2 = dist2(rng);
    Slot* slot2 = emptys[idx2];

    if (slot1->is_left)
        slot1->parent->l_child = nullptr;
    else
        slot1->parent->r_child = nullptr;
    if (slot2->is_left)
        slot2->parent->l_child = slot1->itself;
    else
        slot2->parent->r_child = slot1->itself;
}

void HierarchyNode::buildPreOrder() {
    if (!root) return;
    pre_order.clear();
    vector<AFSNode*> stack;
    stack.push_back(root);

    while (!stack.empty()) {
        AFSNode* node = stack.back();

        stack.pop_back();
        pre_order.push_back(node);
        if (node->r_child) stack.push_back(node->r_child);
        if (node->l_child) stack.push_back(node->l_child);
    }
}
void HierarchyNode::buildInOrder() {
    if (!root) return;
    in_order.clear();

    vector<AFSNode*> stack;
    AFSNode* node = root;
    assert(node);

    while (!stack.empty() || node) {
        while (node) {
            stack.push_back(node);
            node = node->l_child;
        }
        node = stack.back();
        stack.pop_back();

        in_order.push_back(node);
        node = node->r_child;
    }
}

AFSNode* HierarchyNode::rebuildRecur(int pre_start, int pre_end,
                                     int in_start, int in_end,
                                     unordered_map<AFSNode*, int>& inorderIndex) {
    if (pre_start > pre_end || in_start > in_end) return nullptr;

    AFSNode* new_root = pre_order[pre_start];
    int rootIdx = inorderIndex[new_root];
    int leftSize = rootIdx - in_start;

    new_root->l_child = rebuildRecur(pre_start + 1, pre_start + leftSize,
                                     in_start, rootIdx - 1, inorderIndex);

    new_root->r_child = rebuildRecur(pre_start + leftSize + 1, pre_end,
                                     rootIdx + 1, in_end, inorderIndex);

    return new_root;
}

void HierarchyNode::rebuildTree() {
    unordered_map<AFSNode*, int> inorderIndex;
    for (AFSNode* n : pre_order) {
        n->l_child = n->r_child = nullptr;  // drop previous wiring
    }
    for (int i = 0; i < in_order.size(); ++i)
        inorderIndex[in_order[i]] = i;
    root = rebuildRecur(0, pre_order.size() - 1, 0, in_order.size() - 1, inorderIndex);
}