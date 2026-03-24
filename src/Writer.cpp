#include "Writer.hpp"
using namespace std;

unique_ptr<DataMgr> Writer::Writer::write() {
    ofstream output_file(output_path, ios::out);

    if (output_file.fail()) {
        cout << "output file opening failed" << endl;
        exit(1);
    }
    writeOutput();
    return move(dataMgr);
}


inline void Writer::writeOutput() {
    ofstream output_file;
    output_file.open(output_path);
    int area = computeArea();
    // cout << area << endl;

    output_file << "Area " << area << '\n';
    output_file << "NumHardBlocks " << dataMgr->AllBlocks.size() << '\n';
    for (auto& b : dataMgr->AllBlocks) {
        output_file << b.first << " ";
        output_file << b.second->x << " " << b.second->y << " " ;
        if(b.second->rotate) output_file << "1" << '\n';
        else output_file << "0" << '\n';
    }

    output_file.close();
}