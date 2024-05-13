//Inclusion des fichiers nécessaires au bluetooth
#include "lpc17xx_uart.h"	// UART pour le bluetooth

#include "touch\lcd_api.h"	// Pour écrire sur l'écran 
#include "touch\ili_lcd_general.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"

#include "GestionMana.h"	// Gestion du mana (Besoin de Diminution et Affichage ici)

// Récupération des variables déclarées dans globaldec.h
extern int messagebluetooth;
extern char MessageRecu;
extern int mana;

// Fonctions de communicationbluetooth.c
void InitialisationBluetooth(void);
void UART0_IRQHandler(void); 
void InterruptionBluetooth(void);
