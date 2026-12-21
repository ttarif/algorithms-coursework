#include "BloomFilter.h"
#include "HashFunctions.h"

/**
 * Implement insert() correctly
 */
void BloomFilter::insert(const string & s) {
    auto hashSize = hash_functions.size();
    for(unsigned int i = 0; i < hashSize; i++) {
        auto hashfxn = hash_functions[i];
        int idx = hashfxn(s) % M;
        bits[idx] = 1;
    }
}

/**
 * Implement find() correctly
 */
bool BloomFilter::find(const string & s) {
    auto hashSize = hash_functions.size();
    for(unsigned int i = 0; i < hashSize; i++) {
        auto hashfxn = hash_functions[i];
        int idx = hashfxn(s) % M;
        if(bits[idx] == 0)
            return false;
    }
    return true;
}
