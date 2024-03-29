#ifndef _BLUETOOTH_H
#define _BLUETOOTH_H

#include "lpc17xx_uart.h"
#include "lpc17xx_pinsel.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"
#include "globaldec.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

extern int GameMode;
extern int speed;
extern void jeu(void);

void InitUART(void); // Initialise le module HC-05
void SendString(char *); // Envoie une chaine de caractère via bluetooth : carte --> téléphone
void UART0_IRQHandler(void); // Interruption qui permet de lire le message reçu via bluetooth : téléphone --> carte 
void InterrutpionUART(void);

#endif
