#include <msp430.h> 


/**
 * main.c
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;                 // Stop watchdog timer

    // Configure UART
     UCA1CTLW0 |= UCSWRST;                     // Put eUSCI in reset
     UCA1CTLW0 |= UCSSEL__SMCLK;
     // Baud Rate calculation
     UCA1BR0 = 8;                              // 1000000/115200 = 8.68
     UCA1MCTLW = 0xD600;                       // 1000000/115200 - INT(1000000/115200)=0.68
                                               // UCBRSx value = 0xD6 (See UG)

     // Configure UART pins
     P4SEL1 &= ~BIT2;
     P4SEL0 |= BIT2;

     P1DIR |= BIT0;
     P1OUT &= ~BIT0;
     // Disable the GPIO power-on default high-impedance mode
     // to activate previously configured port settings
     PM5CTL0 &= ~LOCKLPM5;

     UCA1CTLW0 &= ~UCSWRST;                    // Initialize eUSCI

     UCA1IE |= UCRXIE;
     __enable_interrupt();

     while(1){

     }

     return 0;
}

#pragma vector=USCI_A1_VECTOR
__interrupt void USCI_A1_ISR(void)
{
    if(UCA1RXBUF =='t')
    {
        P1OUT ^= BIT0;
    }
}





