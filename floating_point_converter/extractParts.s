/*
 * Filename: extractParts.s
 * Author: Tarek Tarif
 * Userid: cs30s120bv
 * Date: 7/30/2020
 * Sources of help: Lecture Notes, Discussion Section, Piazza Posts.
 */

@ tell the assembler what the hardware is
	.arch   armv6		        @ armv6 instruction set
	.cpu    cortex-a53	        @ cpu type
	.syntax unified 	        @ allow modern syntax

@ List external functions called and #define and "magic" numbers
	.extern printf		        @ print functionality
	.global extractParts   		@ make main global for linking
	.equ    FP_OFFSET, 0 	        @ fp offset in frame
	.equ	hexMant, 0xff000000	@ value in hex for mantissa digits
	.equ	hexbit, 0x800000	@ value in hex to account for extra bit
	.equ	expbit, 23		@ shift right by 23 to get expbit
	.equ	sign, 31		@ value to shift right for sign bit
	.equ	malloc, 20		@ allocate 20 bytes of memory
	.equ	minus, -20		@ access beginning of stack
	.equ	exponent, 127		@ value subtracted to reach exp value
	.equ	Bin, -16		@ allocate 4 bytes for long
	.equ	NULL, 0x0	        @ NULL character, '\0'
	.equ	EXIT_SUCCESS, 0         @ successful return from main
	.equ	lower8, -8		@ lower frame pointer
	.equ	nextbyte, 4		@ go to next byte

@ read-only data segment
	.section .rodata 	        @ start of read-only literals

@ Text segment
	.text			        @ start of the text segment
	.type 	extractParts, %function @ define parseNum to be a function
/*
 * Function Name: extractParts()
 * Function Prototype: void extractParts( unsigned long ieeeBin, 
 *					  ieeeParts_t * fill )
 * Description: Function will take a single-precision IEEE-754 floating point 
 		number ieeeBin and extract its various parts to fill the passed 
		in struct fill 
 * Parameters: floating point number, struct fill  
 * Side Effects: passed in argument is not a proper floating point number 
 * Error Conditions: None
 * Return Value: None
 *
 * Registers used:
 * r0 - loads char from second register, r4, to convert to uppercase.
 * r4 - loads string, char ptr
 */

extractParts:
	push 	{fp} 		        @ stack frame register push
	add 	fp,sp, FP_OFFSET        @ locate our frame pointer
	sub	sp, sp, malloc		@ allocate memory
	
	str	r0, [fp, Bin]		@ store address of allocated byte
	str	r1, [fp, minus]		@ store address of beggining of stack
	ldr	r3, [fp, Bin]		@ load r3 w/ data
	
	bic	r3, r3, hexMant		@ perform AND on bits (23)
	bic	r3, r3, hexbit		@ perform AND on hidden bit
	str	r3, [fp, lower8]	@ store r3 address in stack 
	ldr	r3, [fp, lower8]	@ load address w/ contents
	orr	r3, r3, hexbit		@ perform bitwise OR operand 
	str	r3, [fp, lower8]	@ store address in register
	
	ldr	r3, [fp, Bin]		@ load contents of fp into r3

	lsr	r3, r3, sign		@ logical shift right to get sign bit
	uxtb	r2, r3		        @ extend to 32 bit from 8
	ldr	r3, [fp, minus]		@ load from fp
	strb	r2, [r3]		@ stores byte of data from LSB

	ldr	r3, [fp, Bin]		@ load to register from stack
	lsr	r3, r3, expbit		@ lsr by 23 places for exponent
	uxtb	r3, r3			@ extend Byte w/ zeros
	sub	r3, r3, exponent	@ subtract 127 to get exponent 
	uxtb	r3, r3			@ zero extend byte
	sxtb	r2, r3			@ extend 8 bit to 32 bits, 4 bytes 
	
	ldr 	r3, [fp, minus]		@ load from register
	strb	r2, [r3, 1]		@ store byte in register
	ldr	r2, [fp, lower8]	@ load in from stack
	str	r2, [r3, nextbyte]	@ store address of next byte

	add	sp, fp, FP_OFFSET	@ set fp to current value of sp
	pop 	{fp}       		@ remove stack frame and restore
	bx 	lr 	      	 	@ return to calling function
.end
