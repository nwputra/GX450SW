#ifndef _EEPROMDATA_H
#define	_EEPROMDATA_H

#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include "linearize.h"


// AMP mode
// 0xFF = Normal
// 0x55 = Calibration
//
extern uint8_t		EEmode		EEMEM;


// ADC bandgap voltage
//
extern unsigned int	EEbgv   	EEMEM;


// ADC band data divider
//
extern unsigned char	EEbdd   	EEMEM;


// Temperature limit
//
extern unsigned int	EEmaxt   	EEMEM;


// FWD and REF band table
//
extern LNpoint_t	EEpfwd160[]	EEMEM;
extern LNpoint_t	EEpfwd80[]	EEMEM;
extern LNpoint_t	EEpfwd40[]	EEMEM;

extern LNpoint_t	EEpref160[]	EEMEM;
extern LNpoint_t	EEpref80[]	EEMEM;
extern LNpoint_t	EEpref40[]	EEMEM;

extern LNtable_t	EEtfwd160	EEMEM;
extern LNtable_t	EEtfwd80	EEMEM;
extern LNtable_t	EEtfwd40	EEMEM;

extern LNtable_t	EEtref160	EEMEM;
extern LNtable_t	EEtref80	EEMEM;
extern LNtable_t	EEtref40	EEMEM;

#endif
