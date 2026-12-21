/*
 * Filename: allcaps.s
 * Author: Tarek Tarif
 * Userid: cs30s120bv
 * Date: 7/15/2020
 * Sources of help: Lecture Notes, Discussion Section, Piazza Posts.
 */

@ tell the assembler what the hardware is
	.arch   armv6		@ armv6 instruction set
	.cpu    cortex-a53	@ cpu type
	.syntax unified 	@ allow modern syntax

@ List external functions called and #define and "magic" numbers
	.extern printf		@ print functionality
	.extern putchar		@ writes character to stdout
	.global main   		@ make main global for linking
	.equ    FP_OFFSET, 8 	@ fp offset in frame
	.equ	UC_A, 0x41	@ upper case letter A
	.equ	UC_Z, 0x5a	@ upper case letter Z
	.equ	SMA, 0x61	@ lower case 'a'
	.equ	SMZ, 0x7a	@ lower case 'z'
	.equ	UCDIF, 0x20	@ diff. btwn lower char & upper char
	.equ	NULL, 0x0	@ NULL character, '\0'
	.equ	EXIT_SUCCESS, 0 @ successful return from main

@ read-only data segment
	.section .rodata 	@ start of read-only literals
mesg:   .asciz "hello world!"  @ pre-defined string mesg

@ Text segment
	.text			@ start of the text segment
	.type 	main, %function @ define main to be a function
/*
 * Function Name: main()
 * Function Prototype: int main( int argc, char * argv[] );
 * Description: Function takes a defined string and converts characters to 
 * upper case entirely in assembly language
 * Parameters: None 
 * Side Effects: None
 * Error Conditions: None
 * Return Value: The function returns a value of 0, meaning the functioned
                 returned with EXIT_SUCCESS.
 * 
 * Registers used:
 * r0 - loads char from second register, r4, to convert to uppercase.
 * r4 - loads string, char ptr
 */

main:
	push 	{r4, fp, lr} 	@ stack frame register save
	add 	fp,sp,FP_OFFSET @ locate our frame pointer

	mov	r0, 0		@ clear r0
	ldr	r4, =mesg	@ load message	
	ldrb	r0, [r4]	@ get next char
	cmp	r0, NULL	@ check if char is null
	beq	done

loop:
	cmp	r0, UC_A	@ compare to 'A'
	blt	lower		@ not upper case
	cmp	r0, UC_Z	@ compare to 'Z'
	bgt	lower		@ not upper case
	bl	putchar		@ print UC char
	add	r4, r4, 1	@ increment char ptr
	ldrb	r0, [r4]	@ get next char
	cmp	r0, NULL	@ done if null
	bne	loop
	beq	done

lower:
	cmp	r0, SMA		@ compare to 'a'
	blt	special		@ not a letter
	cmp	r0, SMZ		@ compare to 'z'
	bgt	special		@ not a letter
	sub	r0, r0, UCDIF	@ change char to uppercase
	bl	putchar
	
	add	r4, r4, 1	@ increment char ptr
	ldrb	r0, [r4]	@ get next char
	cmp	r0, NULL	@ done if null
	bne	loop		@ or continue
	beq	done

special:
	bl 	putchar
	add	r4, r4, 1	@ increment char ptr
	ldrb	r0, [r4]	@ get next char
	cmp	r0, NULL	@ check if NULL
	bne	loop		@ not null equals continue
	beq	done

done:	
	mov 	r0,EXIT_SUCCESS @ set return to EXIT_SUCCESS
	sub 	sp,fp,FP_OFFSET @ restore stack frame top
	pop 	{r4, fp, lr} 	@ remove stack frame and restore
	bx 	lr 		@ return to calling function
.end
