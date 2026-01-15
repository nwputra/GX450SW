# Source code for GX-450 Amplifier Controller
# Using ATMEGA328
#
Features:
1. 3 Band selector switch
2. Forward and Reflected power measurement
3. Temperature measurement
4. Protection from High SWR
5. Protection from High Temperature
6. Fan speed control to reduce operational noise
Update 07-Jan-2025
==================

Fix ADC Port change in GX450 Controller Board 
ADC0 = FWD
ADC1 = REF
ADC2 = Temp

Rework on several design changes. Port D definition and IO expander functions


Update 11-Feb-2025
==================

Add Fan control using TXD and RXD pins (define in header.h and ampctrl.c).
Duty cycle is controlled using timer based on temperature reading at timer.c.

Below 40C:
        OPER : Rear fan runs at 50%, Front fan OFF
        STBY : All fans OFF

Above 40C and below 58C:
        OPER : Both Front and Rear fans run between 50% to 90% duty cycle
        STBY : same as above

Above 58C:
        OPER : Both Front and Read fans run at 100% duty cycle
        STBY : same as above


