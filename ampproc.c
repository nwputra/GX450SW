// Amplifier Control Process
// YB1NWP - 2022
//
#include <avr/pgmspace.h>
#include <avr/interrupt.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "headers.h"
#include "globals.h"
#include "hwio.h"
#include "lcd.h"
#include "adc.h"
#include "keyboard.h"
#include "linearize.h"
#include "ampctrl.h"
#include "ampproc.h"



#undef	CALIBRATE
#define CALIBRATE



/********** AMPproc ***********
;
; Subroutine	: AMPproc
; Author	: N. Putra
; Created	: 08/31/22
;
; Description   	: This routine is the FSM amplifier process
;			: 
;			:
;
*/
void AMPproc() 
{
	static uint8_t	TimeSlice = 0;


	// Periodically executed 
	// every 5mS
	//

	if( sema & SMTICK )
	{
		// Clear semaphore
		sema &= ~SMTICK;

		// Keyboard scan function
		KBfsm();

		// Audit the state
		//
		if( (OSstate == TX2) && (PIND & (1<<PDPTT)) )
		{
			// TX2 and PTT is inactive (HIGH)
			BIAS_OFF;
			OSstate	 = RX1;

			// Wait 25mS
			TMdelay  = 25;
		}

		//
		// FSM
		//
		switch( OSstate )
		{
			case STBY :	// Stand by,
					// Power to controller, LPF. But not to Bias
					//
					// Fall through ...
					// .
					// .


			case OPER :	// Operate,
					// PA is powered, and ready to activated
			case TX2 :	// Transmit
			case RX1 :	// Receive
					//
					// Continue with update first line of LCD
					break;

			case PROT1 :	// Enter protection mode
					// Turn off VDD, TRX Relay and bias
					VDD_OFF;
					TRX_RLY_OFF;
					BIAS_OFF;

					// Turn on  PROT LED
					PROT_ON;

					// Protection state
					OSstate = PROT2;


			case PROT2 :	// Stay here until being reset
					break;


			case RESET :	// Reset amplifier conditions
					//
					PROT_OFF;

					// Clear protection reason
					DScmd( 0x80 );
					DSstrpr( (PGM_P)ST10 );
					DScmd( 0x88 );
					DSstrpr( (PGM_P)ST10 );
					SWR = 1.00;
					pFWD = 0;
					pREF = 0;

					// Setup INT0
					EICRA   = 0x00;					// Reset EICRA
					EICRA   = EICRA | (1<<ISC01);			// Interrupt on Falling edge of INT0

					// Clear Protection state
					OSstate = STBY;
					break;
		}
	}



	// Called when timer expires
	// which set to be 20mS
	//
	if( sema & SMTIME )
	{
		// Clear semaphore
		sema  &= ~SMTIME;

		switch( TimeSlice )
		{
			case 0 :	// Calculate Power
					//
					//
					if( ADstate == ADCCPL )
					{
						// Faster and can be calibrated in EEPROM table
						//
						pFWD = LNlinearize( &LNtfwd, vFWD );
						pREF = LNlinearize( &LNtref, vREF );
					
						if( pFWD >= mFWD )
						{
							// New reading is higher than before
							mFWD = pFWD;

							// Make delay of 2 seconds
							TMtimer[0] = 2;
						}
					
						// Do the same here ... 
					
						if( pREF >= mREF )
						{
							// New reading is higher than before
							mREF = pREF;
						}
			
						// ADC Ready
						ADstate = ADIDLE;
					}
					break;


			case 1 :	//
					// Compute SWR only if pFWD is not 0
					//
					if( pFWD > 0 )
					{
						Rho  = 1.0  * sqrt( 1.0 * pREF / pFWD );
					}
					else
					{
						Rho = 0;
						SWR = 1.00;
					}

					// Value must not go or equal 1
					if( Rho < 1.0 )
					{
						// ... need to prevent spikes ...
						// 128 * 5mS = 640mS average
						//
						SWR  = (SWR * (242 / 256)) +  ((1 + Rho) / (1 - Rho) * (14 / 256));
						if( SWR > 9.99 ) SWR = 9.99;
					}
					break;


			case 2 :	//
					// Check for abnormal conditions
					//
					//
					if( Temp > AMPmaxtemp )
					{
						// Overheat at temperature as defined in EEPROM 
						DScmd( 0x88 );
						DSstrpr( (PGM_P)ST10 );
						DScmd( 0x80 );
						DSstrpr( (PGM_P)ST07 );

						OSstate = PROT1;
					}
					else if( SWR > 2.0 )
					{
						// High SWR
						DScmd( 0x88 );
						DSstrpr( (PGM_P)ST10 );
						DScmd( 0x80 );
						DSstrpr( (PGM_P)ST08 );
	
						DScmd( 0x8C );
						DSprnum( SWR * 100, 2, 0x8B );

						// Display FWD & REF
						DSprnum( pFWD, 0, 0xC0 );
						DSdata( 'W' );
						DSprnum( pREF, 0, 0xC5 );

						OSstate = PROT1;
					}
					else if( pFWD > 525 )
					{
						// High Power
						DScmd( 0x88 );
						DSstrpr( (PGM_P)ST10 );
						DScmd( 0x80 );
						DSstrpr( (PGM_P)ST09 );

						// Display FWD & REF
						DSprnum( pFWD, 0, 0xC0 );
						DSdata( 'W' );
						DSprnum( pREF, 0, 0xC5 );
						DSdata( 'W' );
	
						OSstate = PROT1;
					}
					break;


			case 3 :	//
					// First line
					//
					// Do not alter first line when FAULT
					if( OSstate < PROT1 )
					{
						if( AMPstate.b.mode )
						{
							// For calibration of EEPROM
							// Display FWD & REF
							//
							DScmd( 0x80 );
							DSprnum( vFWD,  0, 0x80 );
							DSprnum( vREF,  0, 0x85 );
							DSprnum( band,  0, 0x8C );
							// DSdata( 'C' );
						}
						else
						{
							// Display the bar meter
							//
							// Use mapped value so that full scale of bar graph
							// represent full scale of power
							//
							DSshowbar( pFWD, pREF );
						}
					}
					break;


			case 4 :	//
					// Information on second line 
					// Display FWD, SWR and TEMP
					//
					// 0123456789012345
					// 9999W 1.20 29.3C
					// 9999W9999W 29.3C
			
					DSprnum( mFWD, 0, 0xC0 );
					DSdata( 'W' );
			
					//DSprnum( SWR * 100, 2, 0xC5 );
					DSprnum( mREF, 0, 0xC5 );
					DSdata( 'W' );
			
					DSprnum( Temp, 3, 0xCA );
					DSdata( 'C' );
					break;
		}


		// Next slice process
		//
		//
		if( ++TimeSlice > 4 )
		{
			TimeSlice = 0;
		}
	}
}




/********** AMPtmrhdlr ***********
;
; Subroutine	: AMPtmrhdlr
; Author	: N. Putra
; Created	: 04/13/24
;
; Description   	: This routine is the FSM amplifier process
;			: when timer expires
;			:
;
*/
void AMPtmrhdlr() 
{
	// Timer expires.
	// Proceed with next state accordingly
	//
	//
	switch( OSstate )
	{
		case TX1 :	// Relay should now has been activated 
				// safe to put RF Power
				//
				BIAS_ON;
				OSstate = TX2;

				// Setup INT0
				EICRA   = 0x00;					// Reset EICRA
				EICRA   = EICRA | (1<<ISC01) | (1<<ISC00);	// Interrupt on Rising edge of INT0
				break;

		case RX1 :	// Bias has been disabled
				// now turn off relay
				//
				TRX_RLY_OFF;
				OSstate = OPER;

				// Setup INT0
				EICRA   = 0x00;					// Reset EICRA
				EICRA   = EICRA | (1<<ISC01);			// Interrupt on Falling edge of INT0
				break;
	}
}





// ISR for PTT
//
//
ISR( INT0_vect )
{
	// Disable external interrupt INT0
	cli();
	EIFR	= EIFR  | (1<<INTF0);
	EIMSK	= EIMSK & ~(1<<INT0);



	// PTT activated

	switch( OSstate )
	{
		case OPER :	// PTT status is changed to active
				// Transmit,
				// Start transmit sequence
				// Relay ON

				TRX_RLY_ON;
				OSstate	 = TX1;

				// Wait 25mS as best practice before powering up the amplifier
				TMdelay  = 25;

				break;




		case TX2 : 	// PTT Released
				//
				// Turn off Bias before switching TRX relay
				// So no high power during switching
				//
				BIAS_OFF;
				OSstate	 = RX1;

				// Wait 25mS, well why not 100mS
				TMdelay  = 100;

				break;
	}


	// Enable INT0 again
	EIMSK   = EIMSK | (1<<INT0);
	EIFR    = EIFR  | (1<<INTF0);                   // Clear INT0 flag
	sei();
}

