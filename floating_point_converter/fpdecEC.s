/*
 * Filename: fpdecEC.s
 * Author: Tarek Tarif
 * Userid: cs30s120bv
 * Date: 7/30/2020
 * Sources of help: Lecture Notes, Discussion Section, Piazza Posts.
 */

@ tell the assembler what the hardware is
	.arch   armv6           @ armv6 instruction set
	.cpu    cortex-a53      @ cpu type
	.syntax unified         @ allow modern syntax

@ List external functions called and #define and "magic" numbers
	.extern printf          @ print functionality
	.extern strtoul	        @ convert string to unsigned long integer
	.global main            @ make main global for linking
	.equ    FP_OFFSET, 4    @ fp offset in frame
	.equ	NULL, 0x0	@ NULL character, '\0'
	.equ	EXIT_SUCCESS, 0 @ successful return from main

@ read-only data segment
	.section .rodata 	@ start of read-only literals

@ Text segment
	.text			@ start of the text segment
	.type 	main, %function @ define parseNum to be a function
/*
 * Function Name: fpdecEC()
 * Function Prototype: unsigned long parseNum( char * argv[] )
 * Description: Function takes a defined string and converts characters to 
 * upper case entirely in assembly language
 * Parameters: Passed in command line argument  
 * Side Effects: None
 * Error Conditions: None
 * Return Value: The function returns an unsigned long representation of an
 *		 IEEE-754 floating point number
 * 
 * Registers used:
 * r0 - loads char from second register, r4, to convert to uppercase.
 * r4 - loads string, char ptr
 */

main:
	push 	{fp, lr}  	@ stack frame register save
	add 	fp,sp,FP_OFFSET @ locate our frame pointer

	mov	r0, 0	        @ clear r0
	cmp	r0, 0  	        @ check if char is null
	beq	done
done:	
	mov 	r0,EXIT_SUCCESS @ set return to EXIT_SUCCESS
	sub 	sp,fp,FP_OFFSET @ restore stack frame top
	pop 	{fp, lr}        @ remove stack frame and restore
	bx 	lr              @ return to calling function
.end
