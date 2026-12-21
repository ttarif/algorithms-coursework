#include <fstream>
#include <vector>
#include <iostream>
#include "HCTree.hpp"

using namespace std;

int main(int argc, char** argv) {
  
    if(argc != 3) {
    cout << "./uncompress called with incorrect arguments." << endl;
    return 0;
  }

  if(argc == 3) {
    ifstream in;
    ofstream out;    
    int sum;
    int symbols = 0;
    int sumBytes = 0;
    vector<int> fvector(256);
   
    // Read header from compressed file
    in.open(argv[1], ios::binary);
    if (in.is_open() && in.good()) {
      int size = fvector.size();
      for(int i = 0; i < size; i++) {
        in >> sum;
        fvector[i] = sum;
        if(sum > 0) {
          symbols++;
          sumBytes += sum;
        }
      } 
    }
    else {
      return 0;
    }

    HCTree HCT; // recreate tree
    cout << "Constructing Huffman tree";
    HCT.build(fvector); 
    cout << "...Done" << endl;
   
    // Rewrite char's to output file from bits
    out.open(argv[2], ios::binary);
    BitInputStream BIS = BitInputStream(in);

    cout << "Writing to file...";
    for(int i = 0; i < sumBytes; i++) {
      if(in.is_open()) { // check for any error flags
        if(!in.good()) break;
        if(in.eof()) break;
        out << (char)HCT.decode(BIS);
      }
    }
    cout << "written" << endl;
    out.close();
    in.close();
  }
}
