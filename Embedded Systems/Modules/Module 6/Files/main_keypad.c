#include <msp430.h> 
#include <stdio.h>

/**
 * main.c
 */


#define keyport P1OUT //Keypad Port
#define COL1 (0x10 & P1IN)
#define COL2 (0x20 & P1IN)
#define COL3 (0x40 & P1IN)
#define COL4 (0x80 & P1IN)


unsigned char key_press;
unsigned char i,k,key=0;
unsigned char Key_Val[] = {'1','2','3','A',     // modifying the keypad matrix input to match
                           '4','5','6','B',
                           '7','8','9','C',
                           '*','0','#','D',
                        };

unsigned char get_key(void);
void DelayMs(int Ms);

int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watch dog timer
	unsigned int count=0;
	unsigned char Value=0;
	P1DIR = 0x0F; // Set P1.0 to 2.3 Output ,Set P1.4 to 1.7 Input
	P1REN = 0xFF; // Set P1.0 to 2.7 Pull up Register enable
	P1OUT = 0xF0; // Set P1.0 to 2.7 Out Register.
	P6DIR = 0xFF; // Set P6 outputs
	P6OUT = 0x00; // Set P6 as 0's values

	PM5CTL0 &= ~LOCKLPM5;

	while(1)
	{

	while((count = get_key())==0); //Wait until a key Pressed
	Value = Key_Val[count];
	P6OUT=Value;
	}

	
	return 0;
}

unsigned char get_key(void)
{
    k=1;
    for(i=0;i<4;i++)
    {
        keyport = ((0x01<<i) ^ 0xff);  //Scan for a Key by sending '0' on ROWS
        if(!COL1){  //when a key pressed numbers 1--16 will be returned
            key = k+0;
            while(!COL1);
            return key;
        }
        if(!COL2){
            key = k+1;
            while(!COL2);
            return key;
        }
        if(!COL3){
            key = k+2;
            while(!COL3);
            return key;
        }
        if(!COL4){
            key = k+3;
            while(!COL4);
            return key;
        }
        k+=4;
        keyport |= (0x01<<i);
        }
        return 0;
 }

void DelayMs(int Ms)   //This function is not used, but is a good delay example
 {
     int k;
     while(Ms>0)
     {
         for(k=0;k<104;k++);
         Ms--;
     }
 }
