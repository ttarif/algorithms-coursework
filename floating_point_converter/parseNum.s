/*
 * Filename: parseNum.s
 * Author: Tarek Tarif
 * Userid: cs30s120bv
 * Date: 7/30/2020
 * Sources of help: Lecture Notes, Discussion Section, Piazza Posts.
 */

@ tell the assembler what the hardware is
	.arch   armv6		    @ armv6 instruction set
	.cpu    cortex-a53	    @ cpu type
	.syntax unified 	    @ allow modern syntax

@ List external functions called and #define and "magic" numbers
	.extern strtoul		    @ convert string to unsigned long integer
	.global parseNum   	    @ make parseNum global for linking
	.equ	fSpace, 16	    @ allocate space for stack 
	.equ	base, 0x10	    @ base for strtoul
	.equ	arg1, -20	    @ argv[1] 
	.equ    FP_OFFSET, 4	    @ fp offset in frame
	.equ	NULL, 0x0	    @ NULL character, '\0'
	.equ	EXIT_SUCCESS, 0     @ successful return from main

@ read-only data segment
	.section .rodata 	    @ start of read-only literals

@ Text segment
	.text			    @ start of the text segment
	.type 	parseNum, %function @ define parseNum to be a function
/*
 * Function Name: parseNum()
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
 * r0 - Used to store address of argument and to store string for function
 * r1 - Used to store address of passed in argv and serve as endptr.
 * r2 - Used to denote base for strtoul to denote hex values 
 * r3 - loads string to setup for strtoul
 */

parseNum:

	push 	{fp, lr}    	    @ stack frame register save
	add 	fp,sp,FP_OFFSET     @ locate our frame pointer	
	sub	sp, sp, fSpace      @ allocate space for stack frame
			
	str	r0, [fp, -fSpace]   @ store argc address into r0
	str	r1, [fp, arg1]	    @ store argv address into r1
	ldr	r3, [fp, arg1]      @ load in address contents into r3
	add	r3, r3, FP_OFFSET   @ goto next arg, argv[1]
	ldr	r3, [r3]	    @ load argv[1]
	cmp	r3, NULL	    @ check if NULL
	beq	done		    @ if NULL, end
	mov	r0, r3		    @ setup elements for strtoul, string
	mov	r1, NULL	    @ set endptr to NULL
	mov	r2, base	    @ set base to 16 for hex values
	bl	strtoul		    @ call function to extract unsigned long

done:
	sub 	sp,fp,FP_OFFSET     @ restore stack frame top
	pop 	{fp, lr}    	    @ remove stack frame and restore
	bx 	lr 		    @ return to calling function
.end
