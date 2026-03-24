#include "Parser.hpp"
using namespace std;

size_t hash_combine(size_t seed, size_t value) {
    // Standard way (from boost::hash_combine)
    return (seed ^ (value + 0x9e3779b9 + (seed << 6) + (seed >> 2))) % 33554432;
}

unique_ptr<DataMgr> Parser::parse() {
    string line;
    input_file.open(input_path);
    if (input_file.fail()) {
        cout << "input file opening failed" << endl;
        exit(1);
    }
    dataMgr = make_unique<DataMgr>();
    dataMgr->cheat = 0;
    readBlock();
    readSym();


    return move(dataMgr);
}

void Parser::readBlock() {
    istringstream iss;
    string line, s1, s2, s3;  // sX for redundent info
    string block_name;
    int num_block;
    int w, h;

    // NumHardBlocks 10
    eatNewLine(iss, line);
    //seeding 
    dataMgr->cheat = hash_combine(dataMgr->cheat, hash<string>{}(line));

    iss >> s1 >> num_block;
    dataMgr->AllBlocks.clear();

    // HardBlock hb0 12 331
    for (int i = 0; i < num_block; ++i) {
        eatNewLine(iss, line);
        //seeding 
        dataMgr->cheat = hash_combine(dataMgr->cheat, hash<string>{}(line));
        iss >> s1 >> block_name >> w >> h;

        Block* new_block = new Block(i, w, h, block_name);

        dataMgr->AllBlocks[block_name] = new_block;
    }
}

void Parser::readSym() {
    istringstream iss;
    string line, s1;  // sX for redundent info
    int num_group;
    int num_in_group;
    string group_name, blk1, blk2;
    int x, y;

    // NumSymGroups 2
    eatNewLine(iss, line);
    //seeding 
    dataMgr->cheat = hash_combine(dataMgr->cheat, hash<string>{}(line));
    iss >> s1 >> num_group;
    dataMgr->AllSymGroups.resize(num_group);

    for(int i = 0; i < num_group; ++i){
        // SymGroup sg0 2
        eatNewLine(iss, line);
        //seeding 
        dataMgr->cheat = hash_combine(dataMgr->cheat, hash<string>{}(line));
        iss >> s1 >> group_name >> num_in_group;
        SymGroup* new_group = new SymGroup(i);
        for(int j = 0; j < num_in_group; ++j){
            blk1 = "";
            blk2 = "";  
            // SymPair sp0 sp1
            // SymSelf ss0
            eatNewLine(iss, line);
            //seeding 
            dataMgr->cheat = hash_combine(dataMgr->cheat, hash<string>{}(line));
            iss >> s1 >> blk1 >> blk2;
            if(blk2 != ""){ // sym pair
                Block* block1 = dataMgr->AllBlocks[blk1];
                Block* block2 = dataMgr->AllBlocks[blk2];
                block1->is_sym = true;
                block2->is_sym = true;
                SymPair* new_pair = new SymPair(block1, block2);
                new_group->sym_pairs.push_back(new_pair);
            } else { // self sym
                Block* block1 = dataMgr->AllBlocks[blk1];
                block1->is_sym = true;
                new_group->self_sym_blocks.push_back(block1);
            }
        }
        dataMgr->AllSymGroups[i] = new_group;
    }
}

inline void Parser::eatNewLine(istringstream& iss, string& line) {
    do {
        iss.clear();
        iss.str("");
        getline(input_file, line);
        iss.str(line);

    } while (readEmptyLine(line) && input_file);
}

inline bool Parser::readEmptyLine(string& line) {
    line.erase(std::remove_if(line.begin(), line.end(), ::isspace), line.end());
    return line.size() == 0;
}