#ifndef	_LINEARIZE_H
#define	_LINEARIZE_H

#include <avr/eeprom.h>

typedef struct
{
	uint16_t	adc;
	uint16_t	val;
} LNpoint_t;


// Table for Forward Directional Coupler
// 15 entries
//
typedef struct
{
	uint8_t sz;
	LNpoint_t *pt;
} LNtable_t;


extern LNtable_t	LNtfwd;
extern LNtable_t	LNtref;


uint16_t LNlinearize( LNtable_t *lst, uint16_t adc );
void LNinit( LNtable_t *dst, LNtable_t *src );
void LNslctband( uint8_t band );

#endif
