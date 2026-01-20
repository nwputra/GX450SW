#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include "linearize.h"
#include "eeprom-data.h"


#define		 ADCBGV		1054
#define		 ADCBDD		40
#define		 MAXTEMP	650


// AMP mode
// 0xFF = Normal
// 0x55 = Calibration
//
#define		CALIBRATE
#undef		CALIBRATE

#ifdef CALIBRATE
uint8_t		EEmode	EEMEM = 0x55;
#else
uint8_t		EEmode	EEMEM = 0xFF;
#endif


// ADC bandgap voltage
//
unsigned int	EEbgv   EEMEM = ADCBGV;


// ADC band data divider
//
unsigned char	EEbdd   EEMEM = ADCBDD;


// Temperature limit
//
unsigned int	EEmaxt   EEMEM = MAXTEMP;


LNpoint_t EEpfwd160[] EEMEM =
{
		{    0,   0},
                {  380,   5},
                {  580,  16},
                {  870,  20},
                { 1190,  30},
                { 1370,  40},
                { 1530,  50},
                { 1720,  60},
                { 2120,  90},
                { 2250, 100},
                { 3000, 200},
                { 3600, 300},
                { 4200, 400},
                { 4550, 500},
                { 5020, 600}
};

LNtable_t EEtfwd160 EEMEM = {
  15,
  EEpfwd160
};


LNpoint_t EEpfwd80[] EEMEM =
{
		{    0,   0},
                {  350,   5},
                {  540,  10},
                {  830,  20},
                { 1080,  30},
                { 1280,  40},
                { 1410,  50},
                { 1615,  60},
                { 1850,  80},
                { 2090, 100},
                { 2600, 160},
                { 3400, 300},
                { 3900, 400},
                { 4250, 500},
                { 4600, 600}
};

LNtable_t EEtfwd80 EEMEM = {
  15,
  EEpfwd80
};


LNpoint_t EEpfwd40[] EEMEM =
{
		{    0,   0},
                {  345,   5},
                {  530,  10},
                {  815,  20},
                { 1070,  30},
                { 1247,  40},
                { 1390,  50},
                { 1585,  60},
                { 1840,  80},
                { 2550, 160},
                { 3050, 245},
                { 3350, 300},
                { 3750, 400},
                { 4150, 500},
                { 4400, 600}
};

LNtable_t EEtfwd40 EEMEM = {
  15,
  EEpfwd40
};


LNpoint_t EEpref160[] EEMEM =
{
		{    0,   0},
                {  328,   5},
                {  513,  10},
                {  760,  19},
                { 1064,  30},
                { 1215,  40},
                { 1357,  50},
                { 1555,  60},
                { 1765,  80},
                { 2010, 100}
};

LNtable_t EEtref160 EEMEM = {
  10,
  EEpref160
};


LNpoint_t EEpref80[] EEMEM =
{
		{    0,   0},
                {  325,   5},
                {  500,  10},
                {  730,  19},
                { 1000,  30},
                { 1170,  40},
                { 1310,  50},
                { 1470,  60},
                { 1715,  80},
                { 1960, 100}
};

LNtable_t EEtref80 EEMEM = {
  10,
  EEpref80
};


LNpoint_t EEpref40[] EEMEM =
{
		{    0,   0},
                {  315,   5},
                {  483,  10},
                {  702,  19},
                {  970,  30},
                { 1115,  40},
                { 1260,  50},
                { 1430,  60},
                { 1650,  80},
                { 1850, 100}
};

LNtable_t EEtref40 EEMEM = {
  10,
  EEpref40
};
