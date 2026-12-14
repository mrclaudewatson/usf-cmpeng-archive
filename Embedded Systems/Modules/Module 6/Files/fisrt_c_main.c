#include <msp430.h> 

int  main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer //same as in assembly

	P1DIR |= 0x01; // Set P1.0 to output direction
	P1OUT &= ~BIT0; //Cleaning the pin

	P4DIR &= ~BIT1; //Input
	P4REN  |= BIT1; //Enable resistor
	P4OUT |= BIT1; //pull up resistor
	P4IES |= BIT1; //Int edge high to low

	PM5CTL0 &= ~LOCKLPM5;  //turn I/O

	P4IFG &= ~BIT1; //clearing IRQ flag
	P4IE  |= BIT1; //Enable interrupt
	__enable_interrupt();   //enable maskable interrupts

	while(1){}
	return 0;
}


	// Port 4 interrupt service routine
	#pragma vector=PORT4_VECTOR
	__interrupt void ISR_Port4_4S1(void)
	{
	P1OUT ^= 0x01; // P1.0 = toggle
	P4IFG &= ~BIT1; // P1.4 IFG cleared
	}


