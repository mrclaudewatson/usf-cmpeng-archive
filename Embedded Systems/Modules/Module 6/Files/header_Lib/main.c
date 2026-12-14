#include <msp430.h> 
#include "double.h"


/**
 * main.c
 */

int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
	double v1=2.0;
	double ans=0;


	while(1)
	{
	 ans= calcvalue(v1);
	 ans= 0.0;
	}
	return 0;
}

