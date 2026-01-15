#include <avr/pgmspace.h>
#include "twi.h"
#include "headers.h"
#include "globals.h"
#include "keyboard.h"
#include "keybreak.h"
#include "hwio.h"
#include "lcd.h"
#include "linearize.h"
#include "ampctrl.h"



void F1_B( void )
{
	switch( OSstate )
	{
		case STBY : 	// Switch to OPERATE
				// VDD_ON will turn on OPERATE LED
				VDD_ON;
				OSstate  = OPER;
				break;

		case OPER : 	// Switch to STAND BY
				// VDD_OFF will turn off OPERATE LED
				//
				VDD_OFF;
				OSstate  = STBY;
				break;
	}
	return;
}



void F2_B( void )
{
	switch( OSstate )
	{
		case STBY : 	// Change band only when in STBY 
				// and not in AUTO Mode
				// Band number 0 up to 2
				//
				if( AMPstate.b.autoband == 0 )
				{
					if( ++band > MAXBAND ) band = 0;
					SetLPF( band );
					LNslctband( band );
				}
				else
				{
					// Toggle the Band Data selection
					//
					//
					if( AMPstate.b.bdsel )
					{
						// Yaesu Band Data
						AMPstate.b.bdsel = 0;
					}
					else
					{
						// Icom Band Data
						AMPstate.b.bdsel = 1;
					}
				}
				break;
	}
	return;
}



void F3_B( void )
{
	switch( OSstate )
	{
		case STBY : 	// Change band only when not in AUTO Mode
				// Band number 0 up to 2
				//
				if( AMPstate.b.autoband == 0 )
				{
					if( band == 0 )
					{
						band = MAXBAND;
					}
					else
					{
						band--;
					}
					SetLPF( band );
					LNslctband( band );
				}
				break;


		case PROT2 :	// Reset the amplifier state
				//
				OSstate  = RESET;
				break;
	}
	return;
}



void execBreak()
{
	/* key has been released */

	if( KBrels & (1 << F1) )
	{
		F1_B();				// F1 released
	}

	if( KBrels & (1 << F2) )
	{
		F2_B();				// F2 released
	}

	if( KBrels & (1 << F3) )
	{
		F3_B();				// F3 released
	}
}



