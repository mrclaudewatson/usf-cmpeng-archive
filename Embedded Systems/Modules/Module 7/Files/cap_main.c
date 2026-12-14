#include <msp430.h> 
int state=0,val1=0,val2=0,count=0,time,press=0,overflow=0; //Declare necessary variables
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer

    P2DIR&=~BIT3; //Set P2.3 as input
    P2REN|=BIT3; //Enable pullup/pulldown resistors for P2.3
    P2OUT|=BIT3; //Set P2.3 to have pull up resistors
    P2IE|=BIT3; //Enable interrupt on P2.3
    P2IES|=BIT3; //Set interrupt flag on the falling edge of logic level on P2.3


    P1DIR|=BIT0; //Set P1.0 as output
    P6DIR|=BIT6; //Set P6.6 as output

    PM5CTL0 &= ~LOCKLPM5;


    TB0CCR0=1000; //Make the Timer0 count from 0 to 10000, which will take  ~0.001 seconds, for debouncing

    TB1CCR0=10000-1; //Setup Timer1 to overflow approximately every 0.01 seconds, to calculate time between key presses
    TB1CCTL1|=CM_3+CCIS_3+SCS+CAP+CCIE; //Setup Timer1 with synchronous capture on both edges, connected to Vcc
    //and generate interrupt on capture
    TB1CTL|=TBSSEL_2+MC_1+TBIE; //Setup Timer1 to run on SMCLK, UP mode and generate interrupt on overflow

    __enable_interrupt(); //Enable maskable interrupts

    __low_power_mode_0(); //Go to low power mode 0

    while(1){

    }
    return 0;
}

#pragma vector=TIMER1_B1_VECTOR
__interrupt void TMR1()
{
    if(TB1IV==TB1IV_TBIFG) //Check if Timer1 overflow caused the interrupt
        //This is now required in this project as we have both Timer1 overflow interrupt
        //and Capture module interrupt generated in this project
    {
        if(press==1) overflow++; //If first key press was already detected, increment the overflow counter
        TB1CTL&=~(TBIFG); //Reset overflow flag
    }
    else //If Capture module caused the interrupt
    {
        if(press==0) //If first press was not detected
        {
            press++; //This is the first press, make press=1
            overflow=0; //Reset overflow counter to start counting overflows from now
            val1=TB1CCR1; //Save the value of Timer1 at the time of first key press
        }
        else //If this is the second key press
        {
            val2=TB1CCR1; //Save the value of Timer1 at the time of second key press

            time=((val2-val1)/10000)+overflow; //Calculate the time between the key presses

            if(time<50) //If the time is less than 0.5 seconds
            {
                P1OUT|=BIT0;P6OUT&=~BIT6; //Turn on red LED
            }
            else if(time<100) //If time is less than 1 sec
            {
                P6OUT|=BIT6;P1OUT&=~(BIT0); //Turn on green LED
            }
            else
            {
                P1OUT|=(BIT0); //Otherwise turn on both LEDs
                P6OUT|=BIT6;
            }
            press=0; //Reset press variable
        }
        TB1CCTL1&=~(CCIFG); //Reset Capture Flag
    }
}


#pragma vector=PORT2_VECTOR
__interrupt void P2_Function()
{
    count=0; //Reset count
    TB0CTL|=TBSSEL_2+MC_1+TBIE; //Start Timer0 with SMCLK clock source, UP mode and enable overflow interrupt
    state=(P2IN&BIT3)>>3; //Save the state of the switch
    P2IE&=~BIT3; //Disable interrupt on P2.3, now the Timer will take care of Debouncing
    P2IFG&=~BIT3; // Reset Port1 interrupt flag
}

#pragma vector=TIMER0_B1_VECTOR
__interrupt void TMR0()
{
    if(TB0IV==TB0IV_TBIFG)   //Check if Timer0 overflow caused the interrupt
        //This would be required in projects where multiple interrupts have
        //the same interrupt vector. Here it is only optional.
    {
        if(state==((P2IN&BIT3)>>3)) //If the state of the LED is the same
            count++; //Increment the counter variable
        else
        {
            count=0; //If not same, reset the counter variable
            state=((P2IN&BIT3)>>3); //And save the present state of the switch
        }
        if(count==10) //If the state has been consistently the same
        {
            if(state==0) //If the switch was pressed
                TB1CCTL1^=1<<12; //Trigger the Capture module
            P2IE|=BIT3; //We have handled the debouncing, now we again enable interrupt on P2.3, for it to again detect switch bounce
            TB0CTL=0; //Stop the Timer
            TB0CTL|=TBCLR; //Clear the Timer counter
        }

        TB0CTL&=~(TBIFG); //Reset the interrupt flag
    }
}
