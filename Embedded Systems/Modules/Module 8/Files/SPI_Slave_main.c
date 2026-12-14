#include <msp430.h>

int main(void)
{
    WDTCTL = WDTPW|WDTHOLD;                   // Stop watchdog timer

    P1SEL1 &= ~BIT5;                    // set 3-SPI pin as second function
    P1SEL0 |= BIT5;
    P1SEL1 &= ~BIT6;
    P1SEL0 |= BIT6;
    P1SEL1 &= ~BIT7;
    P1SEL0 |= BIT7;

    P6DIR |= BIT6; // Set P6.6 to output direction
    P6OUT &= ~BIT6; //Cleaning the pin

    PM5CTL0 &= ~LOCKLPM5;                     // Disable the GPIO power-on default high-impedance mode
                                                 // to activate previously configured port settings

    UCA0CTLW0 |= UCSWRST;                     // **Put state machine in reset**
    UCA0CTLW0 |= UCSYNC;                      // 3-pin, 8-bit SPI slave
    UCA0CTLW0 &= ~UCMST;
    //UCA0CTLW0 |= UCSSEL__SMCLK;                // Select SM_CLK
    //UCA0BRW =10;
    UCA0CTLW0 &= ~UCSWRST;                    // **Initialize USCI state machine**


    UCA0IE |= UCRXIE;                         // Enable USCI_A0 RX interrupt
    __enable_interrupt();       // enable interrupts
}


#pragma vector=EUSCI_A0_VECTOR
__interrupt void EUSCI_A0_ISR(void)

{
    while (!(UCA0IFG&UCTXIFG));               // USCI_A0 TX buffer ready?
    P6OUT = UCA0RXBUF;                    // Echo received data
    __delay_cycles(150000);
}
