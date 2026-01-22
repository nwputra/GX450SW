#ifndef _HEADERS_H
#define	_HEADERS_H

#include <stdint.h>

typedef union {
	struct {
		unsigned int	relays:3;
		unsigned int	trx:1;
		unsigned int	oper:1;
		unsigned int	nc:1;
		unsigned int	bias:1;
		unsigned int	ptt:1;
	} b;

	uint8_t	c;
} LPFctrl_t;



typedef union {
	struct {
		unsigned int	opersw:1;
		unsigned int	pttline:1;
		unsigned int	autoband:1;
		unsigned int	mode:1;
		unsigned int	temph:1;
		unsigned int	overdrv:1;
		unsigned int	highswr:1;
		unsigned int	bdsel:1;
	} b;

	uint8_t	c;
} AMPstate_t;


#define		LPFADDR		0x20			// LPF control relay
#define		LCDADDR		0x27			// LCD address
#define		ADCADDR		0xEF			// ADC
#define		LCDLINELENGTH	16			// LCD Characters length


// LCD interface
//
//
#define		DSRS		0x01			// Display RS bit
#define		DSRW		0x02			// Display RW bit
#define		DSEN		0x04			// Display EN bit
#define		DSBL		0x08			// Display backlit


//
// PORTD definitions
//
//
// FAN is using PD0 and PD1. TXD and RXD is not used here.
// If Serial is used, FAN should be moved somewhere.
//
#define		DOWN_RST	7
#define		UP_AUTO		6
#define		OPER_STBY	5
#define		PDPROT		4
#define		PDINT1		3
#define		PDPTT		2
#define		PDTXD		1
#define		RFAN		1
#define		PDRXD		0
#define		FFAN		0

// Band definition
//
#define		MAXBAND		B40M
#define		B160M		0
#define		B80M		1
#define		B40M		2
#define		TXEN		3
#define		OPREN		4
#define		BIASEN		6

// State Machine
//
#define		STBY		0
#define		OPER		1
#define		TX1		2
#define		TX2		3
#define		RX1		4
#define		RX2		5
#define		PROT1		6
#define		PROT2		7
#define		RESET		8


// Semaphore Flags
//
//
#define		SMTIME		0x01
#define		SM1LCD		0x02
#define		SM2LCD		0x04
#define		SMTICK		0x08


// Process slices
//
//
#define		SLADC		0
#define		SLSWR		1
#define		SLFSM		2
#define		SLDS1		3
#define		SLDS2		4
#define		SLPR2		5



extern LPFctrl_t		LPFctrl;
extern AMPstate_t		AMPstate;
extern unsigned int 		AMPmaxtemp;
extern volatile unsigned char	band;
extern volatile unsigned char	tmp;
extern volatile unsigned char	sema;
extern char			state;
extern char			buff[17];

extern unsigned char		DSbutton;
extern unsigned char		DSled;

// Measurements
//
extern unsigned int 		mFWD;
extern unsigned int		mREF;
extern unsigned int 		pINP;
extern volatile unsigned int 	pFWD;
extern volatile unsigned int	pREF;
extern unsigned int 		vINP;
extern unsigned int 		vFWD;
extern unsigned int		vREF;
extern unsigned int		vBDT;
extern float 			Rho;
extern float 			SWR;
extern float			Vdd;
extern unsigned int		Temp;

extern const char		ST03[];
extern const char		ST04[];
extern const char		ST05[];
extern const char		ST06[];
extern const char		ST07[];
extern const char		ST08[];
extern const char		ST09[];
extern const char		ST10[];

#endif
