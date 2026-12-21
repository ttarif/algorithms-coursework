#include <algorithm>
#include <string>
#include <vector>
#include "BWT.h"
using namespace std;

/**
* String to rotate order of string 
**/
string rotateOrder(const string & str) {
    return str.substr(1) + str.at(0);
}
/**
 * Implement bwt() correctly
 */
string bwt(const string & s) {
    /* YOUR CODE HERE */
    vector<string> stringArray;
    stringArray.push_back(s);
    int strlen = s.length();
    for(int i = 1; i<strlen; i++) {
        stringArray.push_back(rotateOrder(stringArray[i-1]));
    }
    sort(stringArray.begin(), stringArray.end());
    
    string bwtstring;
    for(string &n: stringArray) {
        int strlen = n.length();
        char c = n.at(strlen-1);
        bwtstring.push_back(c);
    }
    return bwtstring;
}

