#include <map>
#include <string>
#include <vector>
#include "SuffixArray.h"
using namespace std;

/**
 * Implement suffix_array() correctly
 */
vector<unsigned int> suffix_array(const string & s) {
    /* YOUR CODE HERE */
    vector<unsigned int> suffixArray;
    map<string, int> mapSuffix;
    int strlen = s.length();
    for(int i = 0; i<strlen; i++) {
        mapSuffix[s.substr(i, strlen)] = i;
    }
    for(auto const &map: mapSuffix) {
        suffixArray.push_back(map.second);
    }
    return suffixArray;
}
