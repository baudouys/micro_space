#ifndef GESTIONMANA_H
#define GESTIONMANA_H

#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "lpc17xx_uart.h"	// UART pour le bluetooth
#include "global.h"

// Fonctions de GestionMana.c
void AugmentationMana(void);
void DiminutionMana(void);
void AffichageMana(void);

#endif
