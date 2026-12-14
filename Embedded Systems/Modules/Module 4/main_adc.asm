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
			CLR.w	P2OUT
			mov.b	#0FFh, &P2DIR
			bis.b	#BIT2, &P1SEL0
			bis.b	#BIT2, &P1SEL1
			bic.w	#0001h, &PM5CTL0

			mov.w   #0210h, &ADCCTL0
			mov.w   #0220h, &ADCCTL1
			mov.w   #0020h, &ADCCTL2
			mov.w   #0002h, &ADCMCTL0
                                            
convert:
			mov.w   #0213h, &ADCCTL0
here:		bit.w	#BIT0, &ADCIFG
			jz		here
			mov.w	ADCMEM0, P2OUT
			jmp 	convert
			nop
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
            
