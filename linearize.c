#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include <stdlib.h>
#include "headers.h"
#include "linearize.h"
#include "eeprom-data.h"


// RAM data copy of EEPROM
//
LNpoint_t	LNpfwd[15];
LNtable_t	LNtfwd = { 0, LNpfwd };
LNpoint_t	LNpref[15];
LNtable_t	LNtref = { 0, LNpref };



const LNtable_t* const LNfwdcal[3] PROGMEM = {
	&EEtfwd160,
	&EEtfwd80,
	&EEtfwd40
};


const LNtable_t* const LNrefcal[3] PROGMEM = {
	&EEtref160,
	&EEtref80,
	&EEtref40
};



LNtable_t 	*ptr;
LNpoint_t	*pp;

void LNslctband( uint8_t band )
{
	uint16_t	i, j;

	// Only 3 table entry
	//
	if( band > 3 )
	{
		return;
	}


	// Get table size
	//
	//
	memcpy_P( &ptr, &(LNfwdcal[band]), sizeof( uint16_t ) );
	j = eeprom_read_byte( &(ptr->sz) );
	LNtfwd.sz = j;

	// Forward Linearization table
	// copy the table's content (EEPROM) to RAM variable
	//
	//
	pp = (LNpoint_t *)eeprom_read_word( (void *)&(ptr->pt) );
	for( i=0; i<j; i++ )
	{
		LNpfwd[i].adc = eeprom_read_word( (void *)&(pp[i].adc) );
		LNpfwd[i].val = eeprom_read_word( (void *)&(pp[i].val) );
	}

	pFWD = LNtfwd.pt[1].adc;
	pREF = LNtfwd.pt[1].val;

	
	// Get table size
	//
	//
	memcpy_P( &ptr, &(LNrefcal[band]), sizeof( uint16_t ) );
	j = eeprom_read_byte( &(ptr->sz) );
	LNtref.sz = j;

	
	// Reflected Linearization table
	//
	//
	pp = (LNpoint_t *)eeprom_read_word( (void *)&(ptr->pt) );
	for( i=0; i<j; i++ )
	{
		LNpref[i].adc = eeprom_read_word( (void *)&(pp[i].adc) );
		LNpref[i].val = eeprom_read_word( (void *)&(pp[i].val) );
	}
}


// linearize the value according to the gradient between 
// two closest points known.
//
uint16_t LNlinearize( LNtable_t *lst, uint16_t adc )
{
	uint32_t grad = 1;
	uint16_t pADC;
	uint16_t pVal;
	uint16_t nADC = 0;
	uint16_t nVal = 0;

	uint8_t  p, q;
   
	// shortcuts for more speed
	pADC = lst->pt[0].adc;
	pVal = lst->pt[0].val;

	if( adc <= pADC )
	{
		// adc is less than minimum on the table
		// return the minimum

		return pVal;
	}

	// if we got here the adc.val is greater than the first one in the table
	// compute the leg's gradient and interpolate
	//
	// Get table size
	q = lst->sz;

	for( p = 1; p < q; p++ )
	{
		// Upper point
		//
		nADC = lst->pt[p].adc;
		nVal = lst->pt[p].val;
		
		if( adc == nADC )
		{
			return nVal;
		}

		// Setup gradient
		// 
		pADC    = lst->pt[ p-1 ].adc;
		pVal    = lst->pt[ p-1 ].val;

		grad 	= (unsigned long)1024 * (nVal - pVal) / (nADC - pADC);

		if( adc < nADC )
		{
			return (uint16_t)((1024L * nVal - grad * (nADC - adc)) / 1024);
		}
	}

	// the adc is greater than any given in the table
	// compute using last leg gradient
	// 
	// NOTE: Ignore compiler warning about uninitialized nVal, nADC and grad.
	return (uint16_t)((1024L * nVal + grad * (adc - nADC)) / 1024);
}


