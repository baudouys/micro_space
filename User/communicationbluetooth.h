#ifndef _BLUETOOTH_H
#define _BLUETOOTH_H

#include "lpc17xx_uart.h"
#include "lpc17xx_pinsel.h"
#include "touch\lcd_api.h"
#include "touch\ili_lcd_general.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"
//#include "globaldec.h"
#include "GestionMana.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//BLUETOOTH
#define BUFFER_SIZE 64 // taille max du buffer de réception
#define UART3_BAUD_RATE 38400

extern int messagebluetooth;
extern char MessageRecu;
extern int mana;


void InitialisationBluetooth(void);
void UART0_IRQHandler(void); 
void InterruptionBluetooth(void);

#endif