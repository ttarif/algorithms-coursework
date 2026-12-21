#include <iostream>
#include <istream>
#include <fstream>
#include "HCTree.hpp"

using namespace std;

int main(int argc, char** argv) {
    if(argc != 3) {
        cout <<"./compress called with incorrect number of parameters"<< endl;
        return 0;
    }
    ifstream in;
    ofstream out;
    unsigned char nChar; 
    int sym = 0;
    int Bytesum = 0;
    // Store number of ASCII values occurring in vector
    vector<int> frequency(256);
    in.open(argv[1], ios::binary);
    if(in.peek() == std::ifstream::traits_type::eof()) {
          ofstream out;
          out.open(argv[2], ios::binary);
          out.close();
          return 0;
    }
    while(1) {
      if (in.is_open()) {
        nChar = in.get(); // get next character
        if(!in.good()) // check for stream error flags
		      break;
        if(in.eof()) // end of file
		      break;
        Bytesum++; // increment # of bytes in file for last byte
	  int size = frequency.size();
      for(int i = 0; i < size; i++) {
        if(nChar == i) {
          frequency[i]++;
            // increment # of unique char's
            if(frequency[i] == 1) {
              sym++;
            }
          }
        }
      }
      else {
        return 0;
      }
    }
    in.close(); // close infile
    cout << "COMPRESSION" << endl;
    cout << "Building Huffman code tree...";
    HCTree HCT;
    HCT.build(frequency); 
    cout << "Tree built" << endl;
    
    // Header to recreate vector in uncompress to rebuild tree
    cout << "writing header..";
    out.open(argv[2], ios::binary);
    if(out.is_open()) {
      int sz = frequency.size();
      for(int i=0;i<sz;i++) {
        out << " " << frequency[i];
      } 
    }
    cout << "done" << endl;

    in.open(argv[1], ios::binary); // open input file
    BitOutputStream BOS = BitOutputStream(out); 
    // encode bits from input file
    cout << "Writing compressed code ...";
    for(int i = 0; i < Bytesum; i++) {
      if (in.is_open()) {
        nChar = in.get();
        if(in.eof()) break;
        if(!in.good()) break;
        HCT.encode(nChar, BOS);
      }
    }
    cout << "Done" << endl;  
    // flush the rest of the bits
    BOS.flush();
    // close the files
    out.close();
    in.close();
  }
