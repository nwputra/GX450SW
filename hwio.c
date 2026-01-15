#include <avr/io.h>

#include "twi.h"
#include "adc.h"
#include "headers.h"


void SetLPF( uint8_t band )
{
	// Input parameter is 0 to 2 for band 160m to 40m
	// 160m will turn on relay at P0,
	// 80m  will turn on relay at P1,
	// 40m  will turn on relay at P2
	//

	LPFctrl.b.relays = (1 << band);

	I2CwrData( LPFADDR,  	(LPFctrl.b.bias << BIASEN) | 
				(LPFctrl.b.oper << OPREN) | 
				(LPFctrl.b.trx  << TXEN) | 
				(LPFctrl.b.relays & 0x07) );
}



void SetOPER( uint8_t voper )
{
	// Input parameter is 0 for standby
	// or 1 for operate
	//
	//
	LPFctrl.b.oper = (voper > 0) ? 1 : 0;

	I2CwrData( LPFADDR,  	(LPFctrl.b.bias << BIASEN) | 
				(LPFctrl.b.oper << OPREN) | 
				(LPFctrl.b.trx  << TXEN) | 
				(LPFctrl.b.relays & 0x07) );
}



void SetTRX( uint8_t vtrx )
{
	// Input parameter is 0 for RX
	// or 1 for TX
	//
	//
	LPFctrl.b.trx = (vtrx > 0) ? 1 : 0;

	I2CwrData( LPFADDR,  	(LPFctrl.b.bias << BIASEN) | 
				(LPFctrl.b.oper << OPREN) | 
				(LPFctrl.b.trx  << TXEN) | 
				(LPFctrl.b.relays & 0x07) );
}



void SetBIAS( uint8_t vbias )
{
	// Input parameter is 0 for no Bias
	// or 1 for enable Bias
	//
	//
	LPFctrl.b.bias = (vbias > 0) ? 1 : 0;

	I2CwrData( LPFADDR,  	(LPFctrl.b.bias << BIASEN) | 
				(LPFctrl.b.oper << OPREN) | 
				(LPFctrl.b.trx  << TXEN) | 
				(LPFctrl.b.relays & 0x07) );
}
