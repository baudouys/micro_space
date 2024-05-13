#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"

#include "lpc17xx_uart.h"	// UART pour le bluetooth


// Récupération des variables de globaldec.h nécessaires ici
extern char MessageRecu ;
extern int messagebluetooth;
extern int mana;
extern char MessageEnvoye[10];

// Fonctions de GestionMana.c
void InitialisationMana(void);
void AugmentationMana(void);
void DiminutionMana(void);
void AffichageMana(void);