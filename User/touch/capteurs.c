#include "capteurs.h"
#include "lpc_types.h"
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"

extern Bool Capteur_contact_a;
extern Bool Capteur_contact_n;
extern Bool Capteur_moisissure_a;
extern Bool Capteur_moisissure_n;
extern Bool Flag_capteur;
extern unsigned char position_joueur;

void initialisation_capteurs(){
	PINSEL_CFG_Type config;
	config.Portnum = 0;
	config.Pinnum = 0;
	config.Funcnum = 0;
	config.Pinmode = PINSEL_PINMODE_PULLDOWN; // On configure P0.0 et P0.1 comme PULLDOWN
	config.OpenDrain = PINSEL_PINMODE_NORMAL; // Ainsi lorsqu'un capteur sera appuyé on lira un 1 et 0 sinon
	PINSEL_ConfigPin(&config);
	config.Pinnum = 1;
	PINSEL_ConfigPin(&config);
  GPIO_SetDir(0, 0x3, 0); // Bit 0 pour le contact et bit 1 pour le moisisure
	position_joueur = 2;
}

void acquisition_capteurs(){
	uint32_t lecture_capteur;
	Flag_capteur = FALSE;
	lecture_capteur = GPIO_ReadValue(0);
	if(lecture_capteur & (1<<0)){Capteur_contact_n = TRUE;} // Si c'est un 1, c'est que c'est appuyé et contact = TRUE
	else{Capteur_contact_n = FALSE;}
	if((lecture_capteur & (1<<1))>>1){Capteur_moisissure_n = TRUE;} // Si c'est un 1, c'est que c'est appuyé et moisissure = TRUE
	else{Capteur_moisissure_n = FALSE;}
}

void deplacement_joueur(){
  if(Capteur_contact_n && (Capteur_contact_n != Capteur_contact_a)){
	  if(position_joueur != 0){position_joueur = position_joueur - 1;}
	}
	if(Capteur_moisissure_n && (Capteur_moisissure_n != Capteur_moisissure_a)){
	  if(position_joueur != 3){position_joueur = position_joueur + 1;}
	}
}