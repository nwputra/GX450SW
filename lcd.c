// Amplifier Controller
// YB1NWP (c) 2022
// version 1.0
//
//

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "twi.h"
#include "timer.h"
#include "headers.h"
#include "lcd.h"


unsigned char		lcdt;



/********* DSinit ***********
;
; Subroutine	: DSinit
; Author	: N. Putra
; Created	: 04/29/03
;
; Description   	: This routine will initialize LCD with
;			: 4 bit interface
;			: 
; Register Affected     : Flags set accordingly
; Returns 		: Non zero in case of error
;
*/
int DSinit( void )
{
	int rc = 0;

	/* Delay > 15mS, may be power up condition
	 * Specification mentions of sending Init Command 3 times
	 * With delay >15mS, >4mS, >100uS
	 *
	 */
	delayMS( 20 );

	/* Software Reset command (0x30) */
	rc += I2CwrData( LCDADDR, 0x30 );
	rc += I2CwrData( LCDADDR, 0x30 | DSEN );
	rc += I2CwrData( LCDADDR, 0x30 );

	/* Delay >4 mS */
	delayMS( 5 );

	/* Software Reset command (0x30) */
	rc += I2CwrData( LCDADDR, 0x30 );
	rc += I2CwrData( LCDADDR, 0x30 | DSEN );
	rc += I2CwrData( LCDADDR, 0x30 );

	/* Delay >100 uS */
	delay10US( 25 );

	/* Software Reset command (0x30) */
	rc += I2CwrData( LCDADDR, 0x30 );
	rc += I2CwrData( LCDADDR, 0x30 | DSEN );
	rc += I2CwrData( LCDADDR, 0x30 );

	/* Delay >100 uS */
	delay10US( 25 );

	/* Software Initialization command (0x20) = 4databit */
	rc += I2CwrData( LCDADDR, 0x20 );
	rc += I2CwrData( LCDADDR, 0x20 | DSEN );
	rc += I2CwrData( LCDADDR, 0x20 );

	/* Delay 5 mS */
	delayMS( 5 );

	/* Clear LCD control */
	lcdt = 0;

	/* Return non zero on errors */
	return rc;
}



/********** DScmd ***********
;
; Subroutine	: DScmd
; Author	: N. Putra
; Created	: 04/28/03
;
; Description   	: This routine will send command to LCD
;			: via 4 bit interface
;			: B7-4 = Data
;			: B3   = Backlit
;			: B2   = EN
;			: B1   = RW LOW (write)
;			: B0   = RS LOW
;			:
;
; Register Affected     : Flags set accordingly
; Cycle Time		: 23
*/
void DScmd( unsigned char cmd  )
{
	unsigned char tmp;

	tmp = cmd << 4;

	cli();
	lcdt = (lcdt & 0x0F) | (cmd & 0xF0);
	I2CwrData( LCDADDR, lcdt );				// Send high nibble first
	I2CwrData( LCDADDR, lcdt | DSEN );			// Strobe it
	I2CwrData( LCDADDR, lcdt );				//

	lcdt = (lcdt & 0x0F) | (tmp & 0xF0);
	I2CwrData( LCDADDR, lcdt );				// Now send the lower nibble 
	I2CwrData( LCDADDR, lcdt | DSEN );			// Strobe it
	I2CwrData( LCDADDR, lcdt );				//
	sei();

	/* Delay 5mS, we do not read BUSY flag here */
	// delayMS( 5 );
	DSbusy();
}




/********** DSdata ***********
;
; Subroutine	: LCDdata
; Author	: N. Putra
; Created	: 04/28/03
;
; Description   	: This routine will send data to LCD
;			: via 4 bit interface
;			: B7-4 = Data
;			: B3   = Backlit
;			: B2   = EN
;			: B1   = RW LOW (write)
;			: B0   = RS HIGH
;			:
;
; Register Affected     : Flags set accordingly
; Cycle Time		: 23
;
*/
void DSdata( unsigned char dta )
{
	unsigned char tmp;

	tmp = dta << 4;

	cli();
	lcdt = (lcdt & 0x0F) | (dta & 0xF0);
	I2CwrData( LCDADDR, lcdt | DSRS );			// Send high nibble first, RS=1
	I2CwrData( LCDADDR, lcdt | DSRS | DSEN );		// Strobe it
	I2CwrData( LCDADDR, lcdt | DSRS );			//

	lcdt = (lcdt & 0x0F) | (tmp & 0xF0);
	I2CwrData( LCDADDR, lcdt | DSRS );			// Now send the lower nibble 
	I2CwrData( LCDADDR, lcdt | DSRS | DSEN );		// Strobe it
	I2CwrData( LCDADDR, lcdt | DSRS );			//
	sei();

	/* Delay 5mS, we do not read BUSY flag here */
	// delayMS( 5 );
	DSbusy();
}




void DSstrpr( const char *ptr )
{
	unsigned char i;

	strcpy_P( (char *)buff, ptr );
	for( i=0; buff[i] != 0x00; i++ )
	{
		DSdata( buff[i] );
	}
}



void DSbusy( void )
{
	unsigned char LCDstatus;

	cli();
	lcdt = 0xF0 | DSRW;					// DSRS = 0 (Command Mode), DSRW = 1 (Read Mode), DSEN = 0
	I2CwrData( LCDADDR, lcdt );				// Set high nibble HIGH

	while( 1 )
	{
		I2CwrData( LCDADDR, lcdt | DSEN );		// Set EN HIGH
		LCDstatus = 0xFF & I2CrdData( LCDADDR );	// Read Busy Flag and Address Counter
		I2CwrData( LCDADDR, lcdt );			//

		I2CwrData( LCDADDR, lcdt | DSEN );		// Set EN HIGH 
		I2CrdData( LCDADDR );				// Read remaining of Address Counter but just discard it
		I2CwrData( LCDADDR, lcdt);			//

		if( (LCDstatus & 0x80) == 0 )
		{
			// No longer busy
			break;
		}
	}

	lcdt = lcdt & ~DSRW;
	I2CwrData( LCDADDR, lcdt );				// RW back to write mode (DSRW = 0)
	sei();
}



/********** DSbar ***********
;
; Subroutine	: DSbar
; Created	: 
;
; Description   : Downloads character generator RAM (used for bar indicator)
;		: address should be set before - lcdSetAddr
;		: 
*/
void DSbar(uint8_t bar)
{
	// 8 line of 5 bit dots
	DSdata(bar);
	DSdata(bar);
	DSdata(bar);
	DSdata(bar);					// separator
	DSdata(bar);
	DSdata(bar);
	DSdata(bar);
	DSdata(bar);					// separator
}



/********** DScginit ***********
;
; Subroutine	: DScginit
; Created	: 
; Description   : Create bar graph in CGRAM
;		: Consists of 8 special character that represents 2 bar display
;		:
*/
void DScginit()
{
	// init LCD Graphic Character Generator
	DScmd(0x40);					// set initial address GCRAM address
	DSbar(0x18);					// code 0 = half
	DSbar(0x1B);					// code 1 = fwd full
}



// Show level bars for forward/reverse signal on 1st display line
// Input value is from 0 to 1024
//
void DSshowbar(uint16_t Fwd, uint16_t Rev)
{
	uint8_t  idx, bar, fpos;
	uint8_t  lidx, hidx, lpos, hpos;
	static   uint16_t  pval = 0;

	/*
	// Initial range from 0 to 1024 Watts
	// One LCD character represent 1024 / LCDLINELENGTH
	// and each half is 1024 / LCDLINELENGTH / 2
	//
	//
	uint8_t	 step = 512 / LCDLINELENGTH / 2;	// make it 512 according to safe power limit
							// 512/16   = 32 ---> one LCD Char = 32W
							// 512/16/2 = 16 ---> one bar      = 16W
	*/

	// Calculate position of bars
	if( pval < Fwd )
	{
		lidx = (pval/16) + (pval % 16 ? 1 : 0);
		hidx = (Fwd /16) + (Fwd  % 16 ? 1 : 0);

		// Full bar
		bar   = 1;
	}
	else
	{
		lidx = (Fwd /16) + (Fwd  % 16 ? 1 : 0);
		hidx = (pval/16) + (pval % 16 ? 1 : 0);

		// Blank bar
		bar   = 32;
	}

	// Update value
	pval = Fwd;


	if( lidx == hidx )
	{
		// Nothing to do
		return;
	}


	// Character position on the left
	// lpos = floor( lidx / 2 );
	//
	// alternative of floor function
	// (saves about 150 bytes )
	//
	// Only if lidx > 0
	//
	if( lidx ) 
	{
		lpos = (uint8_t)((lidx - 1) / 2);
	}
	else
	{
		lpos = 0;
	}

	if( hidx )
	{
		hpos  = (uint8_t)((hidx - 1) / 2);
	}
	else
	{
		hpos = 0;
	}


	// Direction is up
	if( bar == 1 )
	{
		// go to lower location
		DScmd( 0x80 + lpos );

		// final location
		fpos = hidx;
	}
	else
	{
		// go to higher location
		DScmd( 0x80 + hpos );

		// final location
		fpos = lidx;

		// No Shift & Direction Down
		DScmd( 0x04 );
	}


	// idx set to the difference between upper and lower position
	idx  = hpos - lpos;


	// Blank or full at inter positions
	while( idx )
	{
		// Draw either full bar or blank
		DSdata( bar );

		// next position
		idx = idx - 1;
	}


	// Draw on final location
	if( fpos )
	{
		if( fpos % 2 )
		{
			// Half
			DSdata( 0 );
		}
		else
		{
			// Draw full bar
			DSdata( 1 );
		}	
	}
	else
	{
		// Draw blank
		DSdata( 32 );
	}


	// Reset behaviour, No Shift & Direction Up
	DScmd( 0x06 );
}



// conversion of unsigned int (value 0 to 9999) into ASCII string, including decimal point
// decimal = location of '.' symbol. If =0, not used.
// fills the Display buffer (5 characters) at position pointed by idx.
//
void DSprnum( uint16_t x, uint8_t decimal, uint8_t idx )
{
	uint16_t base = 1000;
	uint16_t a, i;

	for( i=0; i<=4; )
	{
		a     = x / base;
		x     = x % base;
		base /= 10;

		if( a > 9 ) a = 9;
		buff[i] = (uint8_t)a + '0';
		i++;

		if( i == decimal )
		{
			buff[i] = '.';
			i++;
		}
	}

	if( decimal == 0 )
	{
		// decimal point not used, append space instead
		buff[i] = ' ';
	}

	i = 0;
	while( i < 3 )
	{
		// if( (BFbuff[i] != '0') || (BFbuff[i] == '.') ) break;
		if( buff[i] != '0' ) break;

		// replace leading zeroes by space
		buff[i] = ' ';
		i++;
	}

	// Print the value at second line of LCD
	// Changed : idx should contains index PLUS 0x80 = first line, or 0xC0 = second line
	//
	DScmd( idx );

	// Print either 4 or 5 character depends on with decimal or not
	a = 4;
	if( decimal ) a++;

	for( i=0; i<a; i++ )
	{
		DSdata( buff[i] );
	}
}

