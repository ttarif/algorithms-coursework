#include "Swap.h"

/**
 * Swap the values of integers a and b (in-place)
 */
void swap(int & a, int & b) {
    /* YOUR CODE HERE */
    int swap=a;
    a=b;
    b=swap;
}
