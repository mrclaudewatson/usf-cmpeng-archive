#include <msp430.h> 

int main(void)
{
  WDTCTL = WDTPW + WDTHOLD;                 // Stop WDT

  P1DIR|=BIT0; //Set P1.0 as output
  P1OUT&=~BIT0; // clear pin
  PM5CTL0 &= ~LOCKLPM5;   ///off high impedance

  TB0CTL = TBSSEL__ACLK + MC__UP + TBCLR;     // ACLK, upmode, clear
  TB0CCR0 = 65000;                             // value to CCR register
  TB0CCTL0 = CCIE;                             // CCR0 interrupt enabled
  TB0CCTL0&=~(CCIFG);                          // Clear interrupt flag
  __enable_interrupt();                       //Enable maskable interrupts
  __low_power_mode_0();                        //Go to low power mode 0

  while(1){                          // stay here
  }
  return 0;
}

// Timer B1 interrupt service routine  - CCR0 vector

#pragma vector=TIMER0_B0_VECTOR
__interrupt void TMR0 ()
{
    P1OUT ^= BIT0;                 // P1.0 = toggle
    TB0CCTL0&=~(CCIFG);           // Clear interrupt flag
}
