#include <avr/io.h>
#include <avr/interrupt.h>
#include "headers.h"
#include "globals.h"
#include "timer.h"
#include "ampproc.h"
#include "adc.h"

#include <util/delay.h>





/* ********** ATMEGA8 Timer 2 Compare Match Initialization **********
;
; Subroutine	: CTC2init
; Author	: N. Putra
; Created	: no record
; Last Update   : Nov 8-2010  - Initial work on CTC2
;		: Sept 4-2022 - Adapt for ATMEGA 168
*/
void TMtmr2init()
{
   	TCCR2A 	= (1 << COM2A0) | (1 << WGM21);			// Configure timer 2 as CTC
								// With toggle OC2A on compare match
								// For charge pump generator, generating 500Hz signal

	TCCR2B	= (1 << CS22) | (1 << CS21);			// Timer at CLKio/256 (CS22:CS21:CS20 = 110)
								// WGM21:WGM20 = 10 -> CTC Mode

   	TIMSK2 	|= (1 << OCIE2A); 				// Enable CTC Timer 2A interrupt

	OCR2A    = 62;						// Set CTC compare value
								// 16MHz / 256 = 62500 Hz = 16 uS
								// 1mS = 1000uS = 62.5 * 16uS
								// Use 62 * 16uS =  992uS period x 1
								// And 63 * 16uS = 1008uS period x 1
								// Result in exact 2mS
   	sei(); 							// Enable global interrupts
	TMcnt	= 0;

	OSALCTR = 20;						// 20mS interval
	TMdelay	= 0;						// ...
	TMtick	= 5;						// ...
	TMsec	= 4;						// 1 S interval timer
	TMdtc	= 0;						// Fan duty cycle
	TMtimer[0] = 0;						//
}






/* ********** Timer 2 Compare Match ISR **********
;
; Subroutine	: TIMER2_COMP_vect
; Author	: N. Putra
; Created	: no record
; Last Update   : July 4-2004 - Feature for Keyer
;		: Oct 23-2009 - Port to AVR
;		: May 18-2010 - Use CTC instead OVF
;		: Nov  8-2010 - Use CTC 2 for ATMEGA8
;
; Description   	: Schedule tasks every 1mS
;			: No longer using ISR( TIMER2_OVF_vect )
;
*/
ISR( TIMER2_COMPA_vect )
{
	// When TMcnt has reach 1, adjust the reload value
	// and restore back otherwise
	//
	if( ++TMcnt > 0 )
	{
		TMcnt = 0;
		OCR2A = 63;
	}
	else
	{
		OCR2A = 62;
	}


	// ADC process
	ADCproc();

	// Fan control
	//
	// TMdtc is time counter for fan.
	// It is decremented every 1mS.
	//

	if( TMdtc )
	{
		if( --TMdtc == 0 )
		{
			// Fan off
			//
			PORTD &= ~((1 << FFAN) | (1 << RFAN));
		}
	}

	/* Refresh speed every 20mS */
	if( (-- OSALCTR) == 0 )
	{
		// Timer expires, set flag
		OSALCTR = 20;
		sema   |= SMTIME;

		if( --TMsec == 0 )
		{
			TMsec = 50;				// Prescale to 1 Second

                        if( TMtimer[0] )			// Timer 0
                        {
				// Timer 0
				if( --TMtimer[0] == 0 )
				{
					// User timer expired
					// Set mFWD and mREF
					mFWD = pFWD;
					mREF = pREF;
				}
			}
		}


		// Fan control
		//
		if( PORTD & (1 << FFAN) )
		{
			// Fan is on
		}
		else
		{
			// Fan is off
			TMdtc = 0;

			// Calculate the duty based on temperature
			//
			if( Temp > 550 ) 
			{
				// Full speed
				//
				TMdtc = 39;
			}
			else if( Temp > 380 )
			{
				TMdtc = 5 + ((Temp - 380) / 5);
			}

			if( TMdtc != 0 )
			{
				// Fan on
				//
				PORTD |= ((1 << FFAN) | (1 << RFAN));
			}
			else if( OSstate == OPER || OSstate == TX2 )
			{
				// Make rear fan 50% duty
				// when temperature is below threshold
				PORTD ^= (1 << RFAN);
			}
			else
			{
				// Make sure all fans are off
				PORTD &= ~((1 << FFAN) | (1 << RFAN));
			}
		}
	}

	// Periodic timer
	if( TMtick > 0 )
	{
		if( --TMtick == 0 )
		{
			// Timer expires, set flag
			sema |= SMTICK;
			TMtick = 5;
		}
	}

	// User delay timer
	if( TMdelay )
	{
		if( --TMdelay == 0 )
		{
			// Timer expires
			// Call user function
			AMPtmrhdlr();
		}
	}

	TIFR2 = (1 << OCF2A);				// Timer2 INT Flag Reg: Clear Timer Compare Flag
}




void delayMS( unsigned char ms )
{
	unsigned char volatile i;

	for( i=0; i<ms; i++ )
	{
		_delay_ms( 1 );
	}
}



void delay10US( unsigned char tus )
{
	unsigned char volatile i;

	for( i=0; i<tus; i++ )
	{
		_delay_us( 10 );
	}
}


