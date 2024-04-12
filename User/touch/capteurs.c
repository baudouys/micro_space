#include "capteurs.h"
#include "lpc_types.h"
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"

extern Bool Capteur_contact_n;
extern Bool Flag_capteur;

void initialisation_capteurs(){
	PINSEL_CFG_Type config;
	config.Portnum = 1;
	config.Pinnum = 0;
	config.Funcnum = 0;
	config.Pinmode = PINSEL_PINMODE_PULLDOWN;
	config.OpenDrain = PINSEL_PINMODE_NORMAL;
	PINSEL_ConfigPin(&config);
	config.Pinnum = 1;
	PINSEL_ConfigPin(&config);
  GPIO_SetDir(1, 0x3, 0); // Bit 0 pour le contact et bit 1 pour le moisisure
}

void acquisition_capteurs(){
	Flag_capteur = FALSE;
  Capteur_contact_n = TRUE; // Ce qui va bien qui est true ou false
}