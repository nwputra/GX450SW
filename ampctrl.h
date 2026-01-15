#ifndef	_AMPCTRL_H
#define	_AMPCTRL_H
// Amplifier Controller
// YB1NWP - 2022
//
//


// IO Macros
//
#define		BIAS_OFF	SetBIAS( 0 )
#define		BIAS_ON		SetBIAS( 1 )
#define		TRX_RLY_OFF	SetTRX( 0 )
#define		TRX_RLY_ON	SetTRX( 1 )
#define		VDD_OFF		SetOPER( 0 )
#define		VDD_ON		SetOPER( 1 )
//
#define		PROT_OFF	PORTD   |=  (1<<PDPROT)
#define		PROT_ON		PORTD   &= ~(1<<PDPROT)

#endif
