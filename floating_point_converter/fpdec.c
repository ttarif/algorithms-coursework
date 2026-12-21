/*
 * Filename: fpdec.c
 * Author: Tarek Tarif
 * UserId: cs30s120bv
 * Date: 7/29/2020
 * Sources of help: Discussion Section, Lecture, Textbook, Piazza
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pa3.h"
#include "pa3Strings.h"

/*
 * Function Name: fpdec()
 * Function Prototype: int main( int argc, char * argv[] )
 * Description: Parse command line argument, build struct for floating point
 *              parts, and print out the struct's members.
 * Parameters: single-precision IEEE-754 floating point number in hexadecimal
 * Side Effects: Function assumes paramater is a properly formatted floating 
 *               point number in hexadecimal, however doesn't check. 
 * Error Conditions: Incorrect number of arguments; # of parameters != to one
 * Return Value: EXIT_SUCCESS || EXIT_FAILURE
 */

int main( int argc, char * argv[] ) 
{

  //Check for incorrect number of arguments.
  if (argc != 2 ) {

    fprintf( stderr, INVALID_ARGS);   // print error messages to stderr
    fprintf( stderr, SHORT_USAGE);
    return EXIT_FAILURE;              // return failure
  }    
  if (argc == 2 ) {
    unsigned long ieeeBin;            // declare a variable to store result
    ieeeBin = (parseNum(argv));       // store result from parseNum

    ieeeParts_t ieee;
    ieeeParts_t * fill;
    fill = &ieee;

    extractParts( ieeeBin, fill);                         //extract parts

    fprintf(stdout, SIGN_STR, fill->sign );             // print sign bit
    fprintf(stdout, EXP_STR, fill->exp );              // print exponent
    fprintf(stdout, MANTISSA_STR, fill->mantissa );   // print mantissa

    return EXIT_SUCCESS;    
  }
}
