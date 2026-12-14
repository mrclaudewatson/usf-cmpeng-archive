;-------------------------------------------------------------------------------
; MSP430 Assembler Code Template for use with TI Code Composer Studio
;
;
;-------------------------------------------------------------------------------
            .cdecls C,LIST,"msp430.h"       ; Include device header file
            
;-------------------------------------------------------------------------------
            .def    RESET                   ; Export program entry-point to
                                            ; make it known to linker.
;-------------------------------------------------------------------------------
            .text                           ; Assemble into program memory.
            .retain                         ; Override ELF conditional linking
                                            ; and retain current section.
            .retainrefs                     ; And retain any sections that have
                                            ; references to current section.

;-------------------------------------------------------------------------------
RESET       mov.w   #__STACK_END,SP         ; Initialize stackpointer
StopWDT     mov.w   #WDTPW|WDTHOLD,&WDTCTL  ; Stop watchdog timer


;-------------------------------------------------------------------------------
; Main loop here
;-------------------------------------------------------------------------------
init:
			CLR.b	P1OUT					;Clear Port 1 output
			CLR.b	P6OUT					;Clear Port 6 output

			bis.b	#01h,  &P1DIR			;P1.0 output (LED1)
			bis.b	#40h,  &P6DIR			;P6.0 output (LED2)
			bic.w	#0001h, &PM5CTL0		;GPIO power on


main:

			mov.w	#0, R6
for1:
			mov.w	R6, Var1				;
			xor.b	#01h, &P1OUT			;togle bit P1OUT



			mov.w	#0FFFFh, R4				;load FFFF in R4

delay:
			dec.w	R4						;decrement R4
			jnz		delay					;jump to delay until is not zero

			inc R6							;increment R6



			cmp.w	Constant1, R6			;compare Contant1 to R6 (check the addressing mode)

;break next line
			jnz for1						;looping to for1

			xor.b	#40h, &P6OUT			;togle bit P6OUT

			jmp		main					;repeat to main forever
			nop								;no operation
                                            
;------------------------------------------------------------------------------
;Data Allocation
;------------------------------------------------------------------------------
            .data							;goto Data Memory (2000hex)
            .retain 						;Leave this section

Constant1:	.short	20d						;We define Constant1 equal to 20 decimal

Var1:		.space	2						;We declare variable V1
Var2:		.space	2						;We declare variable V2
;NOTE 0x2000 is where the data memory starts  0x8000 for program
;-------------------------------------------------------------------------------
; Stack Pointer definition
;-------------------------------------------------------------------------------
            .global __STACK_END
            .sect   .stack
            
;-------------------------------------------------------------------------------
; Interrupt Vectors
;-------------------------------------------------------------------------------
            .sect   ".reset"                ; MSP430 RESET Vector
            .short  RESET
            
