#include <msp430.h>


char packet[]= {0xA1, 0xC0, 0xA1, 0xC0};
unsigned int position;


int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;                 // Stop watchdog timer

    P1SEL1 &= ~BIT5;                    // set 3-SPI pin as second function
    P1SEL0 |= BIT5;
    P1SEL1 &= ~BIT6;
    P1SEL0 |= BIT6;
    P1SEL1 &= ~BIT7;
    P1SEL0 |= BIT7;


    P4DIR &= ~BIT1;                     // Input Switch
    P4REN |= BIT1;
    P4OUT |= BIT1;
    P4IES |= BIT1;

    PM5CTL0 &= ~LOCKLPM5;                     // Disable the GPIO power-on default high-impedance mode
                                                  // to activate previously configured port settings

    UCA0CTLW0 |= UCSWRST;                     // **Put state machine in reset**
    UCA0CTLW0 |= UCMST|UCSYNC;                  // 3-pin, 8-bit SPI master

    UCA0CTLW0 |= UCSSEL__SMCLK;                // Select SM_CLK
    UCA0BRW =10;                             //



    UCA0CTLW0 &= ~UCSWRST;                    // **Initialize USCI state machine**


    P4IFG &= ~BIT1;
    P4IE |= BIT1;

    UCA0IFG &= ~UCTXIFG;
    UCA0IE |= UCTXIE;                         // Enable USCI_A0 RX interrupt
    __enable_interrupt();

    while(1)
    {

    }
}

#pragma vector=PORT4_VECTOR
__interrupt void ISR_POR4_S1(void)
{
   position=0;
   UCA0TXBUF = packet[position];
   P4IFG &= ~BIT1;

}



#pragma vector=EUSCI_A0_VECTOR
__interrupt void EUSCI_A0_ISR(void)
{

    position ++;
    if(position < sizeof(packet)){
        UCA0TXBUF =packet[position];
    }
    else{
        UCA0IFG &= ~UCTXIFG;
    }
}
