#include "BitInputStream.hpp"
/**
  In the if statement we check if the buffer is
  currenly empty, if so we use the input stream
  to fill the buffer, otherwise we return the 
  MSB
  **/  
int BitInputStream::readBit() {
  if(buffer_index == 8) {
      buffer = in.get();
      buffer_index = 0;
  }
  return 1 & (buffer >> (buffer_index++));  
 }

/**
  First we need to check if we have reached EOF,
  else convert 4 bits from input stream and return
  as int
  **/  
int BitInputStream::readInt() {
    if(in.eof() == true) {
        return -1;
    }
    int bitInteger = 0;
    in.read((char*)&bitInteger, sizeof(bitInteger));
    return bitInteger;
 }
