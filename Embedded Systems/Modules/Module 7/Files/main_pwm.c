#include <msp430.h> 

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;                         // Stop WDT

    // Configure GPIO
    P6DIR |= BIT1;               // P6.1 output
    P6SEL0 |= BIT1;              // P6.1  options select (TB3.2)

    // Configure ADC A1 pin
    P1SEL0 |= BIT1;             // P1.1  options select (ADC)
    P1SEL1 |= BIT1;

    // Disable the GPIO power-on default high-impedance mode
    PM5CTL0 &= ~LOCKLPM5;

    // Configure ADC_12 bits
       ADCCTL0 |= ADCSHT_2 | ADCON;                             // ADCON, S&H=16 ADC clks
       ADCCTL1 |= ADCSSEL_2;                                    // ADCCLK = SMCLOCK
       ADCCTL1 |= ADCSHP;
       ADCCTL2 &= ~ADCRES;                                      // clear ADCRES in ADCCTL
       ADCCTL2 |= ADCRES_2;                                     // 12-bit conversion results
       ADCMCTL0 |= ADCINCH_1;                                   // A1 ADC input select; Vref=AVCC
       ADCIE |= ADCIE0;                                         // Enable ADC conv complete interrupt

       // Setup Timer3_B CCR
    TB3CCR0 = 655;                                  // PWM Period
    TB3CCTL2 = OUTMOD_7;                              // CCR2 reset/set
    TB3CCR2 = 0;                                     // CCR2 PWM duty cycle

      //Setup Timer3_B
    TB3CTL = TBSSEL_1 | MC_1 | TBCLR;                 // ACLK, up mode, clear TBR
    while(1){
        ADCCTL0 |= ADCENC | ADCSC;                           // Sampling and conversion start
        while((ADCIFG & ADCIFG0)==0);
        TB3CCR2 = ADCMEM0/6;
    }
}
