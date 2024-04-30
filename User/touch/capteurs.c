#include "capteurs.h"
#include "lpc_types.h"
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"
#include "touch\CAD.h"

extern Bool Capteur_contact_a;
extern Bool Capteur_contact_n;
extern Bool Capteur_moisissure_a;
extern Bool Capteur_moisissure_n;
extern Bool Flag_capteur;
extern unsigned char position_joueur;

void initialisation_capteurs(){
	PINSEL_CFG_Type config;
	config.Portnum = 0; // Configuration de P0.0 pour le capteur de contact
	config.Pinnum = 0;
	config.Funcnum = 0;
	config.Pinmode = PINSEL_PINMODE_PULLDOWN; // On configure un PULLDOWN, ainsi lorsque le capteur sera appuyé on lira un 1 et 0 sinon
	config.OpenDrain = PINSEL_PINMODE_NORMAL;
	PINSEL_ConfigPin(&config);
  GPIO_SetDir(0, 0x1, 0); // Bit 0 pour le capteur de contact
	config.Pinnum = 24; // Configaration de P0.24 pour le CAN
	config.Funcnum = 1;
	PINSEL_ConfigPin(&config);
	initialisation_CAD(); // Initialisation du convertisseur analogique numerique pour le capteur de moisissure
	lecture_CAD();
	Capteur_contact_n = FALSE; // Initialement on considere que les capteurs sont au repos
	Capteur_moisissure_n = FALSE; // idem
}

void acquisition_capteurs(){
	uint32_t lecture_capteur; // Pour le capteur de contact
	lecture_capteur = GPIO_ReadValue(0); // On lit le capteur de contact
	if(lecture_capteur & (1<<0)){Capteur_contact_n = TRUE;} // Si c'est un 1, c'est qu'il y a un contact donc capteur = TRUE
	else{Capteur_contact_n = FALSE;} // Sinon c'est 0
}

void deplacement_joueur(){
  if(Capteur_contact_n && (Capteur_contact_n != Capteur_contact_a)){
	  if(position_joueur != 0){position_joueur = position_joueur - 1;}
	}
	if(Capteur_moisissure_n && (Capteur_moisissure_n != Capteur_moisissure_a)){
	  if(position_joueur != 3){position_joueur = position_joueur + 1;}
	}
}
