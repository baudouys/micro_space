//===========================================================//
// Projet Micro - INFO1 - ENSSAT - S2 2018							     //
//===========================================================//
// File                : Programme de d�part
// Hardware Environment: Open1768
// Build Environment   : Keil �Vision
//===========================================================//

//Inclusion des fichiers donn�s initialement
#include "lpc17xx_gpio.h"
#include "lpc17xx_pinsel.h"
#include "lpc17xx_libcfg_default.h"
#include "touch\ili_lcd_general.h"
#include "touch\lcd_api.h"
#include "affichagelcd.h"
#include "touch\touch_panel.h"
#include "touch\timer_kivabien.h"
#include "touch\capteurs.h"
#include "LPC17xx.h"
#include <stdio.h>
#include "globaldec.h"
#include "communicationbluetooth.h"
#include "GestionMana.h"
#include "touch\sort.h"

//===========================================================//
// Function: Main
//===========================================================//
int main(void){
	PINSEL_CFG_Type config;
	config.Portnum = 0;
	config.Pinnum = 2;
	config.Funcnum = 0;
	config.Pinmode = PINSEL_PINMODE_PULLDOWN;
	config.OpenDrain = PINSEL_PINMODE_NORMAL;
	PINSEL_ConfigPin(&config);
  GPIO_SetDir(0, 0x2, 1);
	GPIO_ClearValue(0, 0x2);
	position_joueur = 2;
	mana = 5;
	//lcd_Initializtion();
	initialisation_timer();
	initialisation_capteurs();
	InitialisationBluetooth(); // Initialisation du bluetooth
  AffichageMana();
	
  while(1){
    if(Flag_capteur){
			Flag_capteur = FALSE;
		  acquisition_capteurs();
		  deplacement_joueur();
			Capteur_contact_a = Capteur_contact_n; // Comme on va faire une nouvelle acquisition pour le capteur on stocke son etats actuel afin de comparer par la suite
	    Capteur_moisissure_a = Capteur_moisissure_n; // idem
		}
	  if(Flag_affichage){
		  Flag_affichage = FALSE;
		  version_sort();
			if(vitesse_augmenter){
			  GPIO_SetValue(0, 0x2);
			}
			//Affichage
			sort = 0;
	  }
		if(Flag_mana){
		  Flag_mana = FALSE;
			AffichageMana();
		}
    if(Flag_message){	// Si un message bluetooth est detecte (mis � 1 dans l'interruption)
			DiminutionMana();
			Flag_message = FALSE;	// on repasse le messagebluetooth � 0
		}
  }
}

//---------------------------------------------------------------------------------------------	
#ifdef  DEBUG
void check_failed(uint8_t *file, uint32_t line) {while(1);}
#endif
