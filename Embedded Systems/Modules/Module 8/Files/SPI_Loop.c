#include <msp430.h>
#include <stdint.h>

#define CS_PIN     BIT0    // Dummy CS pin on P1.0
#define LED_PIN    BIT1    // Test LED on P1.1

void spi_init(void);
uint8_t spi_transfer(uint8_t byte);
void cs_low(void);
void cs_high(void);

int main(void) {
    WDTCTL = WDTPW | WDTHOLD;

    // Setup CS and LED pins
    P1DIR |= CS_PIN | LED_PIN;
    // P1.5 = SCLK, P1.6 = MOSI, P1.7 = MISO
    P1SEL1 &= ~BIT5;                    // set 3-SPI pin as second function
    P1SEL0 |= BIT5;
    P1SEL1 &= ~BIT6;
    P1SEL0 |= BIT6;
    P1SEL1 &= ~BIT7;
    P1SEL0 |= BIT7;
    P1OUT &= ~LED_PIN;
    PM5CTL0 &= ~LOCKLPM5;
    cs_high();


    spi_init();

    while (1) {
        cs_low();
        uint8_t sent = 0xAB;
        uint8_t received = spi_transfer(sent);
        cs_high();

        // If received matches sent byte, turn on LED
        if (received == sent)
            P1OUT |= LED_PIN;

        else
            P1OUT &= ~LED_PIN;


        __delay_cycles(100000);
    }
}

void spi_init(void) {


    UCA0CTLW0 = UCSWRST;
    UCA0CTLW0 |= UCMST | UCMSB | UCSYNC | UCSSEL_2;
    UCA0BRW =10;
    UCA0CTLW0 &= ~UCSWRST;
}

uint8_t spi_transfer(uint8_t byte) {
    while (!(UCA0IFG & UCTXIFG));
    UCA0TXBUF = byte;
    while (!(UCA0IFG & UCRXIFG));
    return UCA0RXBUF;
}

void cs_low(void)  { P1OUT &= ~CS_PIN; }
void cs_high(void) { P1OUT |= CS_PIN; }
