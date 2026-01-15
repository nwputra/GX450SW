#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include "linearize.h"
#include "eeprom-data.h"


#define		 ADCBGV		1054
#define		 ADCBDD		40
#define		 MAXTEMP	550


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
                {  315,   5},
                {  470,  10},
                {  709,  20},
                {  920,  30},
                { 1072,  40},
                { 1194,  50},
                { 1334,  60},
                { 1536,  80},
                { 1900, 100},
                { 2500, 200},
                { 2825, 300},
                { 3150, 400},
                { 3600, 500},
                { 4000, 600}
};

LNtable_t EEtfwd160 EEMEM = {
  15,
  EEpfwd160
};


LNpoint_t EEpfwd80[] EEMEM =
{
		{    0,   0},
                {  320,   5},
                {  477,  10},
                {  685,  20},
                {  933,  30},
                { 1061,  40},
                { 1181,  50},
                { 1324,  60},
                { 1523,  80},
                { 1875, 130},
                { 2470, 215},
                { 2790, 300},
                { 3100, 400},
                { 3500, 500},
                { 3900, 600}
};

LNtable_t EEtfwd80 EEMEM = {
  15,
  EEpfwd80
};


LNpoint_t EEpfwd40[] EEMEM =
{
		{    0,   0},
                {  324,   5},
                {  480,  10},
                {  690,  20},
                {  923,  30},
                { 1067,  40},
                { 1180,  50},
                { 1327,  60},
                { 1526,  80},
                { 1710, 110},
                { 2260, 200},
                { 2740, 300},
                { 3060, 400},
                { 3472, 500},
                { 3800, 600}
};

LNtable_t EEtfwd40 EEMEM = {
  15,
  EEpfwd40
};


LNpoint_t EEpref160[] EEMEM =
{
		{    0,   0},
                {  250,   5},
                {  372,  10},
                {  553,  20},
                {  740,  30},
                {  848,  40},
                {  936,  50},
                { 1053,  60},
                { 1200,  80},
                { 1450, 100}
};

LNtable_t EEtref160 EEMEM = {
  10,
  EEpref160
};


LNpoint_t EEpref80[] EEMEM =
{
		{    0,   0},
                {  259,   5},
                {  385,  10},
                {  548,  20},
                {  725,  30},
                {  838,  40},
                {  926,  50},
                { 1049,  60},
                { 1196,  80},
                { 1400, 100}
};

LNtable_t EEtref80 EEMEM = {
  10,
  EEpref80
};


LNpoint_t EEpref40[] EEMEM =
{
		{    0,   0},
                {  264,   5},
                {  390,  10},
                {  555,  20},
                {  750,  30},
                {  852,  40},
                {  951,  50},
                { 1068,  60},
                { 1215,  80},
                { 1360, 100}
};

LNtable_t EEtref40 EEMEM = {
  10,
  EEpref40
};
