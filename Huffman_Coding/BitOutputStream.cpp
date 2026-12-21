#include "BitOutputStream.hpp"

/**
 * writeBit writes a bit to the buffer from the LSB parallel to the buffer index.
 * The if statement checks if index is full before preceding with the function.
**/
void BitOutputStream::writeBit(int bit) {
    if(buffer_index == 8) {
        flush();
    }
    buffer |= bit << buffer_index;
    ++buffer_index;


}
/**
* writeInt writes the given int value in 32 bit format.
**/
void BitOutputStream::writeInt(int i) {
    out.write((char*)&i, sizeof(i));
}
/**
* flush resets the buffer and buffer_index in order to write the next bit.
**/
void BitOutputStream::flush() {
    out.put(buffer);
    out.flush();
    buffer_index = buffer = 0; 
}
