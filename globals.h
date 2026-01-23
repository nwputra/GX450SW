#ifndef	_GLOBALS_H
#define	_GLOBALS_H

#include "headers.h"

// LCD
char			buff[17];



// Main Process
volatile unsigned char	tmp;
unsigned char		DSbutton;
unsigned char		DSled;



// OS FSM
unsigned char 		OSstate;
unsigned char 		POSTst;



// Timer
unsigned char 		OSALDIS;
unsigned char		OSALNUM;
unsigned char 		OSSTATE;
unsigned char 		OSALCTR;
unsigned char 		TMcnt;
volatile unsigned char	TMtimer[1];
volatile unsigned int 	TMtick;
volatile unsigned int 	TMdelay;
volatile unsigned char 	TMsec;
volatile unsigned char 	TMpmh;
volatile unsigned char 	TMduty;
volatile unsigned char 	TMdtc;



// Amplifier Control
volatile unsigned char	band;
volatile unsigned char	sema;
unsigned int 		AMPmaxtemp;

LPFctrl_t 		LPFctrl;
AMPstate_t  		AMPstate;



// Amplifier control inputs 
// and changed bits
//
unsigned char		AMPctrl;
unsigned char		AMPctchg;



// Amplifier measurements
//
unsigned int 		mFWD;
unsigned int		mREF;
unsigned int 		pINP;
volatile unsigned int 	pFWD;
volatile unsigned int	pREF;
unsigned int 		vINP;
unsigned int 		vFWD;
unsigned int		vREF;
unsigned int 		vBDT;


float 			Rho;
float 			SWR;
float			Vdd;
unsigned int		Temp;

#endif
