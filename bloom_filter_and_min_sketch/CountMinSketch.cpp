#include <limits>
#include "CountMinSketch.h"
#include "HashFunctions.h"
/**
 * Implement increment() correctly
 */
void CountMinSketch::increment(const string & s) {
    for(unsigned int i = 0; i < K; i++) {
        auto hashfxn = hash_functions[i];
        auto idx = hashfxn(s) % M;
        count[i][idx]+=1;
    }
}
/**
 * Implement find() correctly
 */
unsigned int CountMinSketch::find(const string & s) {
    unsigned int prob = numeric_limits<int>::max();
    for(unsigned int i = 0; i < K; i++) {
        auto hashfxn = hash_functions[i];
        auto idx = hashfxn(s) % M;
        auto curr = count[i][idx];
        if(curr < prob)
            prob = curr;
    }
    return prob;
}
